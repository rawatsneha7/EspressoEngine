#ifndef PRODUCTIVITYANALYZER_H
#define PRODUCTIVITYANALYZER_H

#include <vector>
#include <string>
#include <map>

#include "../models/Repo.h"

class ProductivityAnalyzer {
public:

    int calculateTotalStars(
            const std::vector<Repo>& repos);

    int calculateTotalForks(
            const std::vector<Repo>& repos);

    std::string mostUsedLanguage(
            const std::vector<Repo>& repos);

    double calculateProductivityScore(
            const std::vector<Repo>& repos);

    Repo getTopRepository(
            const std::vector<Repo>& repos);

    void showLanguageBreakdown(
            const std::vector<Repo>& repos);

    std::map<std::string, int> getLanguageStats(
            const std::vector<Repo>& repos);
};

#endif