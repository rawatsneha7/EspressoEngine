#ifndef GITHUBSERVICE_H
#define GITHUBSERVICE_H

#include <chrono>
#include <map>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

#include "../models/Repo.h"

// Raised when GitHub answers with an error (unknown user, rate limit, network failure).
class GitHubError : public std::runtime_error {
public:
    GitHubError(int status, const std::string& message)
        : std::runtime_error(message), status_(status) {}

    // HTTP status EspressoEngine should return to its own client.
    int status() const { return status_; }

private:
    int status_;
};

// Fetches a user's public repositories from the GitHub REST API.
//
// Environment variables:
//   GITHUB_TOKEN    optional personal access token (raises the rate limit from 60 to 5000 requests/hour)
//   GITHUB_API_URL  optional API base URL (default https://api.github.com), useful for tests
class GitHubService {
public:
    explicit GitHubService(std::chrono::seconds cacheTtl = std::chrono::minutes(5));

    // Returns every public repository of `username`, following pagination.
    // Results are cached per user for `cacheTtl`. Throws GitHubError on failure.
    std::vector<Repo> fetchUserRepos(const std::string& username);

    // GitHub usernames: 1-39 characters, alphanumerics or single hyphens, no leading hyphen.
    static bool isValidUsername(const std::string& username);

private:
    struct CacheEntry {
        std::chrono::steady_clock::time_point fetchedAt;
        std::vector<Repo> repos;
    };

    std::string httpGet(const std::string& url, long& status) const;

    std::string apiBase_;
    std::string token_;
    std::chrono::seconds cacheTtl_;
    std::map<std::string, CacheEntry> cache_;
    std::mutex cacheMutex_;
};

#endif
