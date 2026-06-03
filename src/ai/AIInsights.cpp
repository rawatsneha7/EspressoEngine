#include "AIInsights.h"

#include <iostream>
#include <map>

void AIInsights::generateInsights(
        const std::vector<Repo>& repos) {

    int totalStars = 0;

    int totalForks = 0;

    std::map<std::string, int> languageCount;

    for(const auto& repo : repos) {

        totalStars += repo.stars;

        totalForks += repo.forks;

        languageCount[repo.language]++;
    }

    std::cout << "\n===== AI INSIGHTS =====\n";

    // Popularity Insight
    if(totalStars > 5000) {

        std::cout
        << "- Strong open-source popularity detected"
        << std::endl;
    }

    // Fork Insight
    if(totalForks > 1000) {

        std::cout
        << "- High community engagement through forks"
        << std::endl;
    }

    // Language Insight
    std::string dominantLanguage = "Unknown";

    int maxCount = 0;

    for(const auto& pair : languageCount) {

        if(pair.second > maxCount) {

            maxCount = pair.second;

            dominantLanguage = pair.first;
        }
    }

    std::cout
    << "- Most repositories are written in "
    << dominantLanguage
    << std::endl;

    // Portfolio Diversity
    if(languageCount.size() >= 4) {

        std::cout
        << "- Diverse technology portfolio detected"
        << std::endl;
    }

    // Productivity Insight
    if(repos.size() >= 5) {

        std::cout
        << "- Active developer profile identified"
        << std::endl;
    }
}