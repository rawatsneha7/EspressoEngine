#include "ReportExporter.h"

#include <fstream>
#include <iostream>

void ReportExporter::exportTXTReport(
        const std::vector<Repo>& repos) {

       std::ofstream report("DevPulseReport.txt");

       report << "===== DEVPULSE REPORT =====\n\n";

       report << "Total Repositories: "
              << repos.size()
              << "\n\n";

       for(const auto& repo : repos) {

              report << "Repository: "
                     << repo.name
                     << "\n";

              report << "Language: "
                     << repo.language
                     << "\n";

              report << "Stars: "
                     << repo.stars
                     << "\n";

              report << "Forks: "
                     << repo.forks
                     << "\n";

              report << "Issues: "
                     << repo.issues
                     << "\n";

              report << "--------------------------\n";
       }

       report.close();

       std::cout
       << "\nTXT Report Exported Successfully!\n";
}

void ReportExporter::exportCSVReport(
        const std::vector<Repo>& repos) {

       std::ofstream csv("DevPulseReport.csv");

       csv << "Repository,Language,Stars,Forks,Issues\n";

       for(const auto& repo : repos) {

              csv << repo.name << ","
                  << repo.language << ","
                  << repo.stars << ","
                  << repo.forks << ","
                  << repo.issues
                  << "\n";
       }

       csv.close();

       std::cout
       << "CSV Report Exported Successfully!\n";
}