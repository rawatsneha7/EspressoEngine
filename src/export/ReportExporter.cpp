#include "ReportExporter.h"

#include <ctime>
#include <sstream>

namespace {

std::string csvField(const std::string& value) {
    if (value.find_first_of(",\"\n\r") == std::string::npos) return value;
    std::string escaped = "\"";
    for (char c : value) {
        if (c == '"') escaped += '"';
        escaped += c;
    }
    return escaped + "\"";
}

std::string isoDate(std::time_t t) {
    if (t == 0) return "";
    char buf[11];
    std::tm tm{};
#ifdef _WIN32
    gmtime_s(&tm, &t);
#else
    gmtime_r(&t, &tm);
#endif
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm);
    return buf;
}

}  // namespace

std::string ReportExporter::toCSV(const std::vector<Repo>& repos) {
    std::ostringstream csv;
    csv << "Repository,Language,Stars,Forks,Open Issues,Fork,Last Push,URL\r\n";
    for (const auto& repo : repos) {
        csv << csvField(repo.name) << ',' << csvField(repo.language) << ',' << repo.stars << ','
            << repo.forks << ',' << repo.issues << ',' << (repo.isFork ? "yes" : "no") << ','
            << isoDate(repo.pushedAt) << ',' << csvField(repo.url) << "\r\n";
    }
    return csv.str();
}

std::string ReportExporter::toText(const std::string& username, const std::vector<Repo>& repos) {
    std::ostringstream out;
    out << "===== ESPRESSOENGINE REPORT: " << username << " =====\n\n";
    out << "Total repositories: " << repos.size() << "\n\n";
    for (const auto& repo : repos) {
        out << "Repository: " << repo.name << (repo.isFork ? " (fork)" : "") << "\n"
            << "Language:   " << repo.language << "\n"
            << "Stars:      " << repo.stars << "\n"
            << "Forks:      " << repo.forks << "\n"
            << "Issues:     " << repo.issues << "\n"
            << "Last push:  " << isoDate(repo.pushedAt) << "\n"
            << "--------------------------\n";
    }
    return out.str();
}
