#ifndef AIINSIGHTS_H
#define AIINSIGHTS_H

#include <string>
#include <vector>

#include "../analytics/ProductivityAnalyzer.h"
#include "../models/Repo.h"

struct Insight {
    std::string category;  // popularity, activity, focus, community, portfolio
    std::string level;     // positive, neutral, suggestion
    std::string message;
};

// Rule-based insight engine: turns repository metrics into short, readable observations.
class AIInsights {
public:
    explicit AIInsights(const ProductivityAnalyzer& analyzer) : analyzer_(analyzer) {}

    std::vector<Insight> generateInsights(const std::vector<Repo>& repos) const;

private:
    const ProductivityAnalyzer& analyzer_;
};

#endif
