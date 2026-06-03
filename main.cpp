#include "crow/app.h"

#include "src/github/GitHubService.h"
#include "src/analytics/ProductivityAnalyzer.h"

#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {

    crow::SimpleApp app;

    GitHubService githubService;

    ProductivityAnalyzer analyzer;

    // Home Route
    CROW_ROUTE(app, "/")([]() {

        return "EspressoEngine Backend Running!";
    });

    // Analytics API
    CROW_ROUTE(app, "/api/analytics/<string>")
    ([&](std::string username) -> crow::response {

        std::vector<Repo> repos =
                githubService.fetchUserRepos(username);

        int totalStars =
                analyzer.calculateTotalStars(repos);

        int totalForks =
                analyzer.calculateTotalForks(repos);

        std::string topLanguage =
                analyzer.mostUsedLanguage(repos);

        double productivityScore =
                analyzer.calculateProductivityScore(repos);

        json response = {

            {"project", "EspressoEngine"},
            {"username", username},
            {"totalRepos", repos.size()},
            {"totalStars", totalStars},
            {"totalForks", totalForks},
            {"topLanguage", topLanguage},
            {"productivityScore", productivityScore}
        };

        return crow::response(response.dump(4));
    });

    // Repositories API
    CROW_ROUTE(app, "/api/repos/<string>")
    ([&](std::string username) -> crow::response {

        std::vector<Repo> repos =
                githubService.fetchUserRepos(username);

        json response = json::array();

        for(const auto& repo : repos) {

            response.push_back({

                {"name", repo.name},
                {"language", repo.language},
                {"stars", repo.stars},
                {"forks", repo.forks},
                {"issues", repo.issues}
            });
        }

        return crow::response(response.dump(4));
    });

    CROW_ROUTE(app, "/api/languages/<string>")
([&](std::string username) -> crow::response {

    std::vector<Repo> repos =
            githubService.fetchUserRepos(username);

    auto stats =
            analyzer.getLanguageStats(repos);

    json response;

    for(const auto& pair : stats) {

        response[pair.first] = pair.second;
    }

    return crow::response(response.dump(4));
});
    CROW_ROUTE(app, "/api/dashboard/<string>")
([&](std::string username) -> crow::response {

    std::vector<Repo> repos =
            githubService.fetchUserRepos(username);

    int totalStars =
            analyzer.calculateTotalStars(repos);

    int totalForks =
            analyzer.calculateTotalForks(repos);

    std::string topLanguage =
            analyzer.mostUsedLanguage(repos);

    double productivityScore =
            analyzer.calculateProductivityScore(repos);

    Repo topRepo =
            analyzer.getTopRepository(repos);

    auto languageStats =
            analyzer.getLanguageStats(repos);

    json response;

    response["project"] = "EspressoEngine";
    response["username"] = username;

    response["analytics"] = {
            {"totalRepos", repos.size()},
            {"totalStars", totalStars},
            {"totalForks", totalForks},
            {"topLanguage", topLanguage},
            {"productivityScore", productivityScore}
    };

    response["topRepository"] = {
            {"name", topRepo.name},
            {"language", topRepo.language},
            {"stars", topRepo.stars},
            {"forks", topRepo.forks},
            {"issues", topRepo.issues}
    };

    for(const auto& pair : languageStats) {

        response["languages"][pair.first]
                = pair.second;
    }

    return crow::response(response.dump(4));
});
    
    app.port(18080).multithreaded().run();

    return 0;
}