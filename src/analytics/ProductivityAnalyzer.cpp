#include "ProductivityAnalyzer.h"

#include <map>
#include <iostream>

// Total Stars
int ProductivityAnalyzer::calculateTotalStars(
        const std::vector<Repo>& repos) {

    int total = 0;

    for(const auto& repo : repos) {
        total += repo.stars;
    }

    return total;
}

// Total Forks
int ProductivityAnalyzer::calculateTotalForks(
        const std::vector<Repo>& repos) {

    int total = 0;

    for(const auto& repo : repos) {
        total += repo.forks;
    }

    return total;
}

// Most Used Language
std::string ProductivityAnalyzer::mostUsedLanguage(
        const std::vector<Repo>& repos) {

    std::map<std::string, int> languageCount;

    for(const auto& repo : repos) {
        languageCount[repo.language]++;
    }

    int maxCount = 0;

    std::string topLanguage = "Unknown";

    for(const auto& pair : languageCount) {

        if(pair.second > maxCount) {

            maxCount = pair.second;

            topLanguage = pair.first;
        }
    }

    return topLanguage;
}

// Productivity Score
double ProductivityAnalyzer::calculateProductivityScore(
        const std::vector<Repo>& repos) {

    int totalStars = calculateTotalStars(repos);

    int totalForks = calculateTotalForks(repos);

    int repoCount = repos.size();

    if(repoCount == 0)
        return 0;

    return (totalStars * 2 + totalForks)
           / static_cast<double>(repoCount);
}

// Top Repository
Repo ProductivityAnalyzer::getTopRepository(
        const std::vector<Repo>& repos) {

    if(repos.empty()) {

        Repo emptyRepo;

        emptyRepo.name = "No Repository";
        emptyRepo.language = "Unknown";
        emptyRepo.stars = 0;
        emptyRepo.forks = 0;
        emptyRepo.issues = 0;

        return emptyRepo;
    }

    Repo topRepo = repos[0];

    for(const auto& repo : repos) {

        if(repo.stars > topRepo.stars) {
            topRepo = repo;
        }
    }

    return topRepo;
}

// Language Breakdown
void ProductivityAnalyzer::showLanguageBreakdown(
        const std::vector<Repo>& repos) {

    std::map<std::string, int> languageCount;

    for(const auto& repo : repos) {
        languageCount[repo.language]++;
    }

    std::cout << "\n===== LANGUAGE USAGE =====\n";

    for(const auto& pair : languageCount) {

        double percentage =
                (pair.second * 100.0)
                / repos.size();

        std::cout << pair.first
                  << " : "
                  << percentage
                  << "%"
                  << std::endl;
    }
}
std::map<std::string, int>
ProductivityAnalyzer::getLanguageStats(
        const std::vector<Repo>& repos) {

    std::map<std::string, int> languageStats;

    for(const auto& repo : repos) {

        languageStats[repo.language]++;
    }

    return languageStats;
}