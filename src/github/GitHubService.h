#ifndef GITHUBSERVICE_H
#define GITHUBSERVICE_H

#include <vector>
#include "../models/Repo.h"

class GitHubService {
public:
    std::vector<Repo> fetchUserRepos(
            const std::string& username);
};

#endif