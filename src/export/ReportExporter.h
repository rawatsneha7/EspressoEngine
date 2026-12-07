#ifndef REPORTEXPORTER_H
#define REPORTEXPORTER_H

#include <string>
#include <vector>

#include "../models/Repo.h"

// Builds downloadable reports of a user's repositories.
class ReportExporter {
public:
    // RFC 4180 CSV: name, language, stars, forks, open issues, fork flag, last push, url.
    static std::string toCSV(const std::vector<Repo>& repos);

    // Plain-text summary report.
    static std::string toText(const std::string& username, const std::vector<Repo>& repos);
};

#endif
