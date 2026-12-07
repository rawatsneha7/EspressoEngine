#ifndef PRODUCTIVITYANALYZER_H
#define PRODUCTIVITYANALYZER_H

#include <ctime>
#include <map>
#include <string>
#include <vector>

#include "../models/Repo.h"

// Each component is in [0, 1]; the overall score is their weighted sum scaled to 0-100.
struct ScoreBreakdown {
    double activity = 0;     // share of original repos pushed to in the last 90 days   (weight 30%)
    double popularity = 0;   // stars on a log scale, 10k stars = 1                     (weight 25%)
    double community = 0;    // forks on a log scale, ~3k forks = 1                      (weight 15%)
    double diversity = 0;    // distinct languages, 5 or more = 1                        (weight 15%)
    double originality = 0;  // share of repos that are not forks                        (weight 15%)
    double score = 0;        // 0-100
};

struct ProfileSummary {
    int totalRepos = 0;
    int originalRepos = 0;
    int activeRepos = 0;     // original repos pushed to in the last 90 days
    int totalStars = 0;
    int totalForks = 0;
    int openIssues = 0;
    std::string topLanguage = "Unknown";
    double starsPerRepo = 0;
    ScoreBreakdown productivity;
};

class ProductivityAnalyzer {
public:
    // `now` is injectable so the activity window can be tested deterministically.
    explicit ProductivityAnalyzer(std::time_t now = 0);

    int calculateTotalStars(const std::vector<Repo>& repos) const;
    int calculateTotalForks(const std::vector<Repo>& repos) const;
    std::string mostUsedLanguage(const std::vector<Repo>& repos) const;
    ScoreBreakdown calculateProductivityScore(const std::vector<Repo>& repos) const;
    Repo getTopRepository(const std::vector<Repo>& repos) const;
    std::map<std::string, int> getLanguageStats(const std::vector<Repo>& repos) const;
    bool isActive(const Repo& repo) const;

    ProfileSummary summarize(const std::vector<Repo>& repos) const;

    static constexpr int kActiveWindowDays = 90;

private:
    std::time_t now() const;
    std::time_t fixedNow_;
};

#endif
