// EspressoEngine: developer productivity analytics over the GitHub REST API.

#include "crow/app.h"

#include <nlohmann/json.hpp>

#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

#include "src/ai/AIInsights.h"
#include "src/analytics/ProductivityAnalyzer.h"
#include "src/api/JsonMappers.h"
#include "src/export/ReportExporter.h"
#include "src/github/GitHubService.h"

using json = nlohmann::json;

namespace {

crow::response jsonResponse(int status, const json& body) {
    crow::response res(status, body.dump(2));
    res.set_header("Content-Type", "application/json");
    res.set_header("Access-Control-Allow-Origin", "*");
    return res;
}

crow::response errorResponse(int status, const std::string& message) {
    return jsonResponse(status, {{"error", message}, {"status", status}});
}

// Fetches the user's repositories and runs `handler`; GitHub failures become JSON errors.
crow::response withRepos(GitHubService& github, const std::string& username,
                         const std::function<crow::response(const std::vector<Repo>&)>& handler) {
    try {
        return handler(github.fetchUserRepos(username));
    } catch (const GitHubError& e) {
        return errorResponse(e.status(), e.what());
    } catch (const std::exception& e) {
        return errorResponse(500, std::string("Internal error: ") + e.what());
    }
}

json languagesJson(const std::map<std::string, int>& stats) {
    json out = json::object();
    for (const auto& [language, count] : stats) out[language] = count;
    return out;
}

int portFromEnv() {
    const char* port = std::getenv("PORT");
    return port ? std::atoi(port) : 18080;
}

}  // namespace

int main() {
    crow::SimpleApp app;
    GitHubService github;

    CROW_ROUTE(app, "/")([] {
        return jsonResponse(200, {{"service", "EspressoEngine"},
                                  {"status", "running"},
                                  {"endpoints", {"/api/health",
                                                 "/api/dashboard/<username>",
                                                 "/api/analytics/<username>",
                                                 "/api/repos/<username>",
                                                 "/api/languages/<username>",
                                                 "/api/insights/<username>",
                                                 "/api/report/<username>?format=csv|txt"}}});
    });

    CROW_ROUTE(app, "/api/health")([] { return jsonResponse(200, {{"status", "ok"}}); });

    // Everything the dashboard needs in one call.
    CROW_ROUTE(app, "/api/dashboard/<string>")([&](const std::string& username) {
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            ProductivityAnalyzer analyzer;
            AIInsights insights(analyzer);
            return jsonResponse(200, {{"username", username},
                                      {"analytics", analyzer.summarize(repos)},
                                      {"topRepository", analyzer.getTopRepository(repos)},
                                      {"languages", languagesJson(analyzer.getLanguageStats(repos))},
                                      {"insights", insights.generateInsights(repos)},
                                      {"repos", repos}});
        });
    });

    CROW_ROUTE(app, "/api/analytics/<string>")([&](const std::string& username) {
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            json body = ProductivityAnalyzer().summarize(repos);
            body["username"] = username;
            return jsonResponse(200, body);
        });
    });

    CROW_ROUTE(app, "/api/repos/<string>")([&](const std::string& username) {
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            return jsonResponse(200, repos);
        });
    });

    CROW_ROUTE(app, "/api/languages/<string>")([&](const std::string& username) {
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            return jsonResponse(200, languagesJson(ProductivityAnalyzer().getLanguageStats(repos)));
        });
    });

    CROW_ROUTE(app, "/api/insights/<string>")([&](const std::string& username) {
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            ProductivityAnalyzer analyzer;
            return jsonResponse(200, AIInsights(analyzer).generateInsights(repos));
        });
    });

    // Downloadable report: ?format=csv (default) or ?format=txt
    CROW_ROUTE(app, "/api/report/<string>")([&](const crow::request& req, const std::string& username) {
        const char* format = req.url_params.get("format");
        const bool text = format && std::string(format) == "txt";
        return withRepos(github, username, [&](const std::vector<Repo>& repos) {
            crow::response res(200, text ? ReportExporter::toText(username, repos)
                                         : ReportExporter::toCSV(repos));
            res.set_header("Content-Type", text ? "text/plain; charset=utf-8" : "text/csv; charset=utf-8");
            res.set_header("Content-Disposition", "attachment; filename=\"" + username + "-report." +
                                                      (text ? "txt" : "csv") + "\"");
            res.set_header("Access-Control-Allow-Origin", "*");
            return res;
        });
    });

    app.port(portFromEnv()).multithreaded().run();
    return 0;
}
