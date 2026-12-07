#include "AIInsights.h"

#include <cmath>

namespace {

std::string percent(double fraction) {
    return std::to_string(static_cast<int>(std::lround(fraction * 100))) + "%";
}

}  // namespace

std::vector<Insight> AIInsights::generateInsights(const std::vector<Repo>& repos) const {
    std::vector<Insight> out;
    if (repos.empty()) {
        out.push_back({"portfolio", "suggestion",
                       "No public repositories yet. Publishing a first project is the best place to start."});
        return out;
    }

    const ProfileSummary s = analyzer_.summarize(repos);

    // Popularity
    if (s.totalStars >= 5000) {
        out.push_back({"popularity", "positive", "Strong open-source popularity: " +
                       std::to_string(s.totalStars) + " stars across all repositories."});
    } else if (s.totalStars >= 100) {
        out.push_back({"popularity", "positive", "Growing recognition with " +
                       std::to_string(s.totalStars) + " total stars."});
    } else {
        out.push_back({"popularity", "suggestion",
                       "Few stars so far. A clear README, screenshots and a live demo help projects get noticed."});
    }

    // Star concentration
    const Repo top = analyzer_.getTopRepository(repos);
    if (s.totalStars >= 20 && top.stars * 2 > s.totalStars) {
        double share = static_cast<double>(top.stars) / s.totalStars;
        out.push_back({"popularity", "neutral", "\"" + top.name + "\" holds " + percent(share) +
                       " of all stars: the profile is anchored by one flagship project."});
    }

    // Activity
    if (s.originalRepos > 0) {
        double activeShare = static_cast<double>(s.activeRepos) / s.originalRepos;
        if (s.activeRepos == 0) {
            out.push_back({"activity", "suggestion",
                           "No original repository has been updated in the last 90 days."});
        } else if (activeShare >= 0.5) {
            out.push_back({"activity", "positive", "Highly active: " + std::to_string(s.activeRepos) +
                           " of " + std::to_string(s.originalRepos) +
                           " original repositories were updated in the last 90 days."});
        } else {
            out.push_back({"activity", "neutral", std::to_string(s.activeRepos) + " of " +
                           std::to_string(s.originalRepos) +
                           " original repositories were updated in the last 90 days."});
        }
    }

    // Language focus
    auto languages = analyzer_.getLanguageStats(repos);
    languages.erase("Unknown");
    if (!languages.empty()) {
        int topCount = languages[s.topLanguage];
        double share = static_cast<double>(topCount) / repos.size();
        if (share >= 0.6) {
            out.push_back({"focus", "neutral", "Specialist profile: " + percent(share) +
                           " of repositories are written in " + s.topLanguage + "."});
        } else {
            out.push_back({"focus", "positive", "Most repositories are written in " + s.topLanguage +
                           " (" + percent(share) + ")."});
        }
        if (languages.size() >= 4) {
            out.push_back({"focus", "positive", "Diverse technology portfolio spanning " +
                           std::to_string(languages.size()) + " languages."});
        }
    }

    // Community
    if (s.totalForks >= 1000) {
        out.push_back({"community", "positive", "High community engagement: " +
                       std::to_string(s.totalForks) + " forks."});
    }
    if (s.openIssues >= 50) {
        out.push_back({"community", "suggestion", std::to_string(s.openIssues) +
                       " open issues across repositories; triaging them could improve maintainability."});
    }

    // Portfolio composition
    int forks = s.totalRepos - s.originalRepos;
    if (forks * 2 > s.totalRepos) {
        out.push_back({"portfolio", "suggestion", "More than half of the repositories (" +
                       std::to_string(forks) + ") are forks. Original projects showcase skills better."});
    }

    return out;
}
