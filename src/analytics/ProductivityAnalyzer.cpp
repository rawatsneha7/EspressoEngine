#include "ProductivityAnalyzer.h"

#include <algorithm>
#include <cmath>

namespace {

double clamp01(double x) { return std::max(0.0, std::min(1.0, x)); }

double round1(double x) { return std::round(x * 10.0) / 10.0; }

double round2(double x) { return std::round(x * 100.0) / 100.0; }

}  // namespace

ProductivityAnalyzer::ProductivityAnalyzer(std::time_t now) : fixedNow_(now) {}

std::time_t ProductivityAnalyzer::now() const {
    return fixedNow_ != 0 ? fixedNow_ : std::time(nullptr);
}

int ProductivityAnalyzer::calculateTotalStars(const std::vector<Repo>& repos) const {
    int total = 0;
    for (const auto& repo : repos) total += repo.stars;
    return total;
}

int ProductivityAnalyzer::calculateTotalForks(const std::vector<Repo>& repos) const {
    int total = 0;
    for (const auto& repo : repos) total += repo.forks;
    return total;
}

std::map<std::string, int> ProductivityAnalyzer::getLanguageStats(
        const std::vector<Repo>& repos) const {
    std::map<std::string, int> stats;
    for (const auto& repo : repos) stats[repo.language]++;
    return stats;
}

std::string ProductivityAnalyzer::mostUsedLanguage(const std::vector<Repo>& repos) const {
    std::string top = "Unknown";
    int best = 0;
    for (const auto& [language, count] : getLanguageStats(repos)) {
        if (language != "Unknown" && count > best) {
            best = count;
            top = language;
        }
    }
    return top;
}

Repo ProductivityAnalyzer::getTopRepository(const std::vector<Repo>& repos) const {
    if (repos.empty()) {
        Repo none;
        none.name = "No repositories";
        return none;
    }
    // Most stars wins; forks break ties.
    return *std::max_element(repos.begin(), repos.end(), [](const Repo& a, const Repo& b) {
        return a.stars != b.stars ? a.stars < b.stars : a.forks < b.forks;
    });
}

bool ProductivityAnalyzer::isActive(const Repo& repo) const {
    if (repo.pushedAt == 0) return false;
    return std::difftime(now(), repo.pushedAt) <= kActiveWindowDays * 24.0 * 3600.0;
}

ScoreBreakdown ProductivityAnalyzer::calculateProductivityScore(
        const std::vector<Repo>& repos) const {
    ScoreBreakdown s;
    if (repos.empty()) return s;

    int original = 0;
    int activeOriginal = 0;
    for (const auto& repo : repos) {
        if (repo.isFork) continue;
        ++original;
        if (isActive(repo)) ++activeOriginal;
    }

    std::map<std::string, int> languages = getLanguageStats(repos);
    languages.erase("Unknown");

    s.activity = original ? static_cast<double>(activeOriginal) / original : 0.0;
    s.popularity = clamp01(std::log10(1.0 + calculateTotalStars(repos)) / 4.0);
    s.community = clamp01(std::log10(1.0 + calculateTotalForks(repos)) / 3.5);
    s.diversity = clamp01(languages.size() / 5.0);
    s.originality = static_cast<double>(original) / repos.size();

    s.score = round1(100.0 * (0.30 * s.activity + 0.25 * s.popularity + 0.15 * s.community +
                              0.15 * s.diversity + 0.15 * s.originality));
    s.activity = round2(s.activity);
    s.popularity = round2(s.popularity);
    s.community = round2(s.community);
    s.diversity = round2(s.diversity);
    s.originality = round2(s.originality);
    return s;
}

ProfileSummary ProductivityAnalyzer::summarize(const std::vector<Repo>& repos) const {
    ProfileSummary p;
    p.totalRepos = static_cast<int>(repos.size());
    for (const auto& repo : repos) {
        p.openIssues += repo.issues;
        if (!repo.isFork) {
            ++p.originalRepos;
            if (isActive(repo)) ++p.activeRepos;
        }
    }
    p.totalStars = calculateTotalStars(repos);
    p.totalForks = calculateTotalForks(repos);
    p.topLanguage = mostUsedLanguage(repos);
    p.starsPerRepo = repos.empty() ? 0 : round1(static_cast<double>(p.totalStars) / repos.size());
    p.productivity = calculateProductivityScore(repos);
    return p;
}
