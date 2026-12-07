#ifndef JSONMAPPERS_H
#define JSONMAPPERS_H

// nlohmann/json conversions for the API's response types.

#include <ctime>
#include <string>

#include <nlohmann/json.hpp>

#include "../ai/AIInsights.h"
#include "../analytics/ProductivityAnalyzer.h"
#include "../models/Repo.h"

inline std::string toIsoTimestamp(std::time_t t) {
    if (t == 0) return "";
    char buf[21];
    std::tm tm{};
#ifdef _WIN32
    gmtime_s(&tm, &t);
#else
    gmtime_r(&t, &tm);
#endif
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", &tm);
    return buf;
}

inline void to_json(nlohmann::json& j, const Repo& r) {
    j = {{"name", r.name},
         {"description", r.description},
         {"url", r.url},
         {"language", r.language},
         {"stars", r.stars},
         {"forks", r.forks},
         {"issues", r.issues},
         {"fork", r.isFork},
         {"pushedAt", toIsoTimestamp(r.pushedAt)}};
}

inline void to_json(nlohmann::json& j, const ScoreBreakdown& s) {
    j = {{"score", s.score},
         {"activity", s.activity},
         {"popularity", s.popularity},
         {"community", s.community},
         {"diversity", s.diversity},
         {"originality", s.originality}};
}

inline void to_json(nlohmann::json& j, const ProfileSummary& p) {
    j = {{"totalRepos", p.totalRepos},
         {"originalRepos", p.originalRepos},
         {"activeRepos", p.activeRepos},
         {"totalStars", p.totalStars},
         {"totalForks", p.totalForks},
         {"openIssues", p.openIssues},
         {"topLanguage", p.topLanguage},
         {"starsPerRepo", p.starsPerRepo},
         {"productivityScore", p.productivity.score},
         {"scoreBreakdown", p.productivity}};
}

inline void to_json(nlohmann::json& j, const Insight& i) {
    j = {{"category", i.category}, {"level", i.level}, {"message", i.message}};
}

#endif
