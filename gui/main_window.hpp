#ifndef FILE_INTEGRITY_CHECKER_MAIN_WINDOW_HPP
#define FILE_INTEGRITY_CHECKER_MAIN_WINDOW_HPP

#include "fingerprint.hpp"
#include "report_format.hpp"

#include <wx/wx.h>

#include <optional>
#include <string>
#include <thread>

class DropZone;
class wxActivityIndicator;

// Everything one press of Compare produces. Built on a worker thread.
struct CheckOutcome {
    ComparisonReport report;
    FingerprintResult originalFingerprint;
    FingerprintResult checkFingerprint;
};

// Compares the two files and hashes each one. Does no window or terminal I/O.
CheckOutcome runChecks(const std::string& originalPath, const std::string& checkPath);

// Two drop zones, the buttons, a colored result banner, and the same detail
// text the terminal prints.
class MainWindow : public wxFrame {
public:
    MainWindow();

    // Writes the last comparison's report to a new file, like --report.
    // Returns an error message, or an empty string on success.
    std::string saveReportTo(const std::string& path);

private:
    void compare();
    void showOutcome(const CheckOutcome& outcome);
    void saveReport();
    void clear();
    void filesChanged();
    void setBusy(bool busy);
    void showBanner(const wxString& message, const wxColour& colour);
    void showProblem(const wxString& message);

    DropZone* originalZone;
    DropZone* checkZone;
    wxButton* clearButton;
    wxButton* saveButton;
    wxButton* compareButton;
    wxActivityIndicator* spinner;
    wxPanel* banner;
    wxStaticText* bannerText;
    wxTextCtrl* details;

    std::thread worker;                // Runs one comparison at a time.
    std::optional<std::string> lastReportText;
};

#endif
