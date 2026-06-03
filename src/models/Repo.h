#ifndef REPO_H
#define REPO_H

#include <string>

struct Repo {
    std::string name;
    std::string language;
    int stars;
    int forks;
    int issues;
};

#endif