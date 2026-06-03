#include "GitHubService.h"

#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static size_t WriteCallback(
        void* contents,
        size_t size,
        size_t nmemb,
        std::string* output) {

    output->append((char*)contents, size * nmemb);

    return size * nmemb;
}

std::vector<Repo> GitHubService::fetchUserRepos(
        const std::string& username) {

    CURL* curl;
    CURLcode res;

    std::string response;

    std::vector<Repo> repos;

    std::string url =
            "https://api.github.com/users/"
            + username + "/repos";

    curl = curl_easy_init();

    if(curl) {

        curl_easy_setopt(curl,
                         CURLOPT_URL,
                         url.c_str());

        curl_easy_setopt(curl,
                         CURLOPT_WRITEFUNCTION,
                         WriteCallback);

        curl_easy_setopt(curl,
                         CURLOPT_WRITEDATA,
                         &response);

        curl_easy_setopt(curl,
                         CURLOPT_USERAGENT,
                         "EspressoEngine");

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {

            std::cerr
                    << "Curl Error: "
                    << curl_easy_strerror(res)
                    << std::endl;

            curl_easy_cleanup(curl);

            return repos;
        }

        curl_easy_cleanup(curl);
    }

    try {

        json data = json::parse(response);

        // IMPORTANT
        if(!data.is_array()) {

            std::cerr
                    << "GitHub API Error: "
                    << data.dump(4)
                    << std::endl;

            return repos;
        }

        for(const auto& item : data) {

            Repo repo;

            repo.name =
                    item.value("name", "");

            if(item["language"].is_null()) {

                repo.language = "Unknown";
            }
            else {

                repo.language =
                        item["language"];
            }

            repo.stars =
                    item.value(
                            "stargazers_count",
                            0);

            repo.forks =
                    item.value(
                            "forks_count",
                            0);

            repo.issues =
                    item.value(
                            "open_issues_count",
                            0);

            repos.push_back(repo);
        }
    }
    catch(const std::exception& e) {

        std::cerr
                << "JSON Parse Error: "
                << e.what()
                << std::endl;
    }

    return repos;
}