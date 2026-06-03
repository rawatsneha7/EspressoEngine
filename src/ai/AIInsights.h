#ifndef AIINSIGHTS_H
#define AIINSIGHTS_H

#include <vector>
#include <string>

#include "../models/Repo.h"

class AIInsights {
public:

    void generateInsights(
            const std::vector<Repo>& repos);
};

#endif