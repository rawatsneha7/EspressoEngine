#ifndef REPO_H
#define REPO_H

#include <ctime>
#include <string>

// One public GitHub repository, reduced to the fields EspressoEngine analyses.
struct Repo {
    std::string name;
    std::string description;
    std::string url;
    std::string language = "Unknown";
    int stars = 0;
    int forks = 0;
    int issues = 0;
    bool isFork = false;
    std::time_t pushedAt = 0;  // last push, as a UTC timestamp (0 if unknown)
};

#endif
