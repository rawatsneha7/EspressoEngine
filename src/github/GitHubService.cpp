#include "GitHubService.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>

using json = nlohmann::json;

namespace {

constexpr int kPerPage = 100;   // GitHub's maximum page size
constexpr int kMaxPages = 10;   // cap at 1000 repositories per user

size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    output->append(static_cast<char*>(contents), size * nmemb);
    return size * nmemb;
}

std::string envOr(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value && *value) ? std::string(value) : fallback;
}

// Parses GitHub's ISO-8601 UTC timestamps, e.g. "2026-05-01T12:30:00Z".
std::time_t parseTimestamp(const std::string& iso) {
    if (iso.empty()) return 0;
    std::tm tm{};
    std::istringstream in(iso);
    in >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
    if (in.fail()) return 0;
#ifdef _WIN32
    return _mkgmtime(&tm);
#else
    return timegm(&tm);
#endif
}

std::string stringOrEmpty(const json& item, const char* key) {
    auto it = item.find(key);
    return (it != item.end() && it->is_string()) ? it->get<std::string>() : "";
}

Repo parseRepo(const json& item) {
    Repo repo;
    repo.name = stringOrEmpty(item, "name");
    repo.description = stringOrEmpty(item, "description");
    repo.url = stringOrEmpty(item, "html_url");
    std::string language = stringOrEmpty(item, "language");
    repo.language = language.empty() ? "Unknown" : language;
    repo.stars = item.value("stargazers_count", 0);
    repo.forks = item.value("forks_count", 0);
    repo.issues = item.value("open_issues_count", 0);
    repo.isFork = item.value("fork", false);
    repo.pushedAt = parseTimestamp(stringOrEmpty(item, "pushed_at"));
    return repo;
}

}  // namespace

GitHubService::GitHubService(std::chrono::seconds cacheTtl)
    : apiBase_(envOr("GITHUB_API_URL", "https://api.github.com")),
      token_(envOr("GITHUB_TOKEN", "")),
      cacheTtl_(cacheTtl) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

bool GitHubService::isValidUsername(const std::string& username) {
    if (username.empty() || username.size() > 39 || username.front() == '-') return false;
    for (char c : username) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') return false;
    }
    return true;
}

std::string GitHubService::httpGet(const std::string& url, long& status) const {
    std::string body;
    CURL* curl = curl_easy_init();
    if (!curl) throw GitHubError(500, "Could not initialise libcurl");

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Accept: application/vnd.github+json");
    headers = curl_slist_append(headers, "X-GitHub-Api-Version: 2022-11-28");
    if (!token_.empty()) {
        headers = curl_slist_append(headers, ("Authorization: Bearer " + token_).c_str());
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "EspressoEngine");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        throw GitHubError(502, std::string("Could not reach GitHub: ") + curl_easy_strerror(res));
    }
    return body;
}

std::vector<Repo> GitHubService::fetchUserRepos(const std::string& username) {
    if (!isValidUsername(username)) {
        throw GitHubError(400, "Invalid GitHub username: " + username);
    }

    {
        std::lock_guard<std::mutex> lock(cacheMutex_);
        auto it = cache_.find(username);
        if (it != cache_.end() &&
            std::chrono::steady_clock::now() - it->second.fetchedAt < cacheTtl_) {
            return it->second.repos;
        }
    }

    std::vector<Repo> repos;
    for (int page = 1; page <= kMaxPages; ++page) {
        std::string url = apiBase_ + "/users/" + username + "/repos?per_page=" +
                          std::to_string(kPerPage) + "&page=" + std::to_string(page) +
                          "&sort=pushed";
        long status = 0;
        std::string body = httpGet(url, status);

        if (status == 404) throw GitHubError(404, "GitHub user not found: " + username);
        if (status == 403 || status == 429) {
            throw GitHubError(429, "GitHub API rate limit reached. Set GITHUB_TOKEN to raise it.");
        }
        if (status != 200) {
            throw GitHubError(502, "GitHub API returned HTTP " + std::to_string(status));
        }

        json data = json::parse(body, nullptr, false);
        if (data.is_discarded() || !data.is_array()) {
            throw GitHubError(502, "Unexpected response from GitHub API");
        }

        for (const auto& item : data) repos.push_back(parseRepo(item));
        if (data.size() < static_cast<size_t>(kPerPage)) break;  // last page
    }

    std::lock_guard<std::mutex> lock(cacheMutex_);
    cache_[username] = CacheEntry{std::chrono::steady_clock::now(), repos};
    return repos;
}
