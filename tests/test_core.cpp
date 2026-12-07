// Unit tests for the analytics, insights and export modules (no network needed).
// Run with: ctest --test-dir build --output-on-failure

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "ai/AIInsights.h"
#include "analytics/ProductivityAnalyzer.h"
#include "export/ReportExporter.h"
#include "github/GitHubService.h"

namespace {

int failures = 0;

void check(bool condition, const std::string& name) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!condition) ++failures;
}

constexpr std::time_t kNow = 1796601600;  // fixed "today" for deterministic tests
constexpr std::time_t kDay = 24 * 3600;

Repo makeRepo(const std::string& name, const std::string& lang, int stars, int forks,
              bool fork, std::time_t pushedDaysAgo) {
    Repo r;
    r.name = name;
    r.language = lang;
    r.stars = stars;
    r.forks = forks;
    r.isFork = fork;
    r.pushedAt = kNow - pushedDaysAgo * kDay;
    return r;
}

}  // namespace

int main() {
    ProductivityAnalyzer analyzer(kNow);

    const std::vector<Repo> repos = {
        makeRepo("engine", "C++", 120, 30, false, 5),
        makeRepo("dashboard", "JavaScript", 40, 4, false, 200),
        makeRepo("notes", "Unknown", 0, 0, false, 10),
        makeRepo("forked-lib", "Python", 2, 0, true, 1),
    };

    // Totals and top items
    check(analyzer.calculateTotalStars(repos) == 162, "total stars");
    check(analyzer.calculateTotalForks(repos) == 34, "total forks");
    check(analyzer.mostUsedLanguage(repos) != "Unknown", "top language ignores Unknown");
    check(analyzer.getTopRepository(repos).name == "engine", "top repository by stars");
    check(analyzer.getTopRepository({}).name == "No repositories", "top repository of empty list");

    // Summary
    ProfileSummary s = analyzer.summarize(repos);
    check(s.totalRepos == 4 && s.originalRepos == 3, "repo counts");
    check(s.activeRepos == 2, "active repos use 90-day window and skip forks");

    // Score
    ScoreBreakdown b = s.productivity;
    check(b.score > 0 && b.score <= 100, "score within 0-100");
    check(b.originality == 0.75, "originality = 3 of 4 repos");
    check(analyzer.calculateProductivityScore({}).score == 0, "empty profile scores 0");

    // Insights
    AIInsights insights(analyzer);
    check(!insights.generateInsights(repos).empty(), "insights generated");
    check(insights.generateInsights({}).size() == 1, "empty profile gets one suggestion");

    // Export
    Repo tricky = makeRepo("a,\"b\"", "C", 1, 0, false, 1);
    std::string csv = ReportExporter::toCSV({tricky});
    check(csv.find("\"a,\"\"b\"\"\"") != std::string::npos, "CSV escapes commas and quotes");
    check(csv.rfind("Repository,Language", 0) == 0, "CSV header");

    // Username validation
    check(GitHubService::isValidUsername("rawatsneha7"), "valid username");
    check(GitHubService::isValidUsername("some-user"), "hyphenated username");
    check(!GitHubService::isValidUsername("-bad"), "leading hyphen rejected");
    check(!GitHubService::isValidUsername("a/b?x=1"), "path characters rejected");
    check(!GitHubService::isValidUsername(std::string(40, 'a')), "over-long username rejected");

    std::cout << (failures ? "\nFAILED: " : "\nAll tests passed") << (failures ? std::to_string(failures) : "")
              << "\n";
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
