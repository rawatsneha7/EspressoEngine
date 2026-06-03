#ifndef REPORTEXPORTER_H
#define REPORTEXPORTER_H

#include <vector>

#include "../models/Repo.h"

class ReportExporter {
public:

    void exportTXTReport(
            const std::vector<Repo>& repos);

    void exportCSVReport(
            const std::vector<Repo>& repos);
};

#endif