#include "main_window.hpp"

#include "drop_zone.hpp"
#include "file_io.hpp"

#include <wx/activityindicator.h>
#include <wx/filename.h>

namespace {

const wxColour identicalGreen(40, 150, 70);
const wxColour differentRed(200, 45, 45);
const wxColour problemOrange(215, 120, 20);
const wxString detailsPlaceholder = "Byte-by-byte details will appear here.";
const wxString readyStatus = "Drag a file onto each box, or use Choose File.";

} // namespace

CheckOutcome runChecks(const std::string& originalPath, const std::string& checkPath) {
    CheckOutcome outcome;
    outcome.report = describeComparison(originalPath, checkPath);
    if (outcome.report.result.error.empty()) {
        outcome.originalFingerprint = hashFile(originalPath);
        outcome.checkFingerprint = hashFile(checkPath);
    }
    return outcome;
}

MainWindow::MainWindow()
    : wxFrame(nullptr, wxID_ANY, "File Integrity Checker") {
    auto* content = new wxPanel(this);

    auto* heading = new wxStaticText(content, wxID_ANY, "File Integrity Checker");
    heading->SetFont(heading->GetFont().Bold().Scaled(1.5f));
    auto* subtitle = new wxStaticText(
        content, wxID_ANY,
        "Compare a trusted original with a file to check, byte by byte, and see each file's SHA-256.");
    subtitle->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT));

    originalZone = new DropZone(content, "Trusted original");
    checkZone = new DropZone(content, "File to check");
    for (DropZone* zone : {originalZone, checkZone}) {
        zone->onChange = [this] { filesChanged(); };
        zone->onProblem = [this](const wxString& message) { showProblem(message); };
    }

    clearButton = new wxButton(content, wxID_ANY, "Clear");
    saveButton = new wxButton(content, wxID_ANY, "Save Report...");
    compareButton = new wxButton(content, wxID_ANY, "Compare");
    spinner = new wxActivityIndicator(content);
    compareButton->SetDefault(); // Return presses Compare.
    compareButton->Disable();
    saveButton->Disable();
    clearButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { clear(); });
    saveButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { saveReport(); });
    compareButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { compare(); });

    banner = new wxPanel(content);
    bannerText = new wxStaticText(banner, wxID_ANY, "");
    bannerText->SetForegroundColour(*wxWHITE);
    bannerText->SetFont(bannerText->GetFont().Bold().Larger());
    auto* bannerSizer = new wxBoxSizer(wxHORIZONTAL);
    bannerSizer->Add(bannerText, 1, wxALL, 12);
    banner->SetSizer(bannerSizer);
    banner->Hide();

    details = new wxTextCtrl(content, wxID_ANY, detailsPlaceholder, wxDefaultPosition,
                             wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxTE_DONTWRAP);
    details->SetFont(wxFontInfo(12).Family(wxFONTFAMILY_TELETYPE));

    auto* zones = new wxBoxSizer(wxHORIZONTAL);
    zones->Add(originalZone, 1, wxEXPAND | wxRIGHT, 8);
    zones->Add(checkZone, 1, wxEXPAND | wxLEFT, 8);

    auto* buttons = new wxBoxSizer(wxHORIZONTAL);
    buttons->Add(clearButton);
    buttons->AddStretchSpacer();
    buttons->Add(spinner, 0, wxALIGN_CENTRE_VERTICAL | wxRIGHT, 10);
    buttons->Add(saveButton, 0, wxRIGHT, 8);
    buttons->Add(compareButton);

    auto* page = new wxBoxSizer(wxVERTICAL);
    page->Add(heading, 0, wxLEFT | wxRIGHT | wxTOP, 16);
    page->Add(subtitle, 0, wxLEFT | wxRIGHT | wxTOP, 16);
    page->Add(zones, 0, wxEXPAND | wxALL, 16);
    page->Add(buttons, 0, wxEXPAND | wxLEFT | wxRIGHT, 16);
    page->Add(banner, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 16);
    page->Add(details, 1, wxEXPAND | wxALL, 16);
    content->SetSizer(page);

    CreateStatusBar();
    SetStatusText(readyStatus);
    SetMinSize(FromDIP(wxSize(760, 680)));
    SetSize(FromDIP(wxSize(860, 760)));
    Centre();

    // Let a running comparison finish before the window is destroyed.
    Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& event) {
        if (worker.joinable()) {
            worker.join();
        }
        event.Skip();
    });
}

void MainWindow::compare() {
    const std::string originalPath = originalZone->path();
    const std::string checkPath = checkZone->path();
    if (originalPath.empty() || checkPath.empty() || worker.joinable()) {
        return;
    }
    setBusy(true);
    banner->Hide();
    banner->GetParent()->Layout();
    details->SetValue("Comparing...");
    SetStatusText("Comparing " + wxFileName(wxString::FromUTF8(checkPath)).GetFullName() + "...");

    // Reading large files can take a while, so a worker thread does it and the
    // window stays responsive. CallAfter hands the result back to the window's
    // thread, the only thread allowed to change controls.
    worker = std::thread([this, originalPath, checkPath] {
        CheckOutcome outcome = runChecks(originalPath, checkPath);
        CallAfter([this, outcome] { showOutcome(outcome); });
    });
}

void MainWindow::showOutcome(const CheckOutcome& outcome) {
    if (worker.joinable()) {
        worker.join(); // The worker has finished its last step.
    }
    if (IsBeingDeleted()) {
        return; // The window closed during the comparison.
    }
    setBusy(false);
    const ComparisonReport& report = outcome.report;
    if (!report.result.error.empty()) {
        showProblem(wxString::FromUTF8(report.result.error));
        return;
    }
    originalZone->showFingerprint(outcome.originalFingerprint.digest, outcome.originalFingerprint.error);
    checkZone->showFingerprint(outcome.checkFingerprint.digest, outcome.checkFingerprint.error);
    details->SetValue(wxString::FromUTF8(report.text));
    lastReportText = report.text;
    saveButton->Enable();

    const bool identical = report.result.identical();
    showBanner(wxString::FromUTF8(oneLineSummary(report)), identical ? identicalGreen : differentRed);
    SetStatusText(identical ? "Comparison finished. The files match."
                            : "Comparison finished. Save Report keeps a copy of these details.");
}

std::string MainWindow::saveReportTo(const std::string& path) {
    if (!lastReportText) {
        return "Compare two files before saving a report.";
    }
    NewTextFile report;
    std::string error = report.open(path);
    if (error.empty()) {
        report.write(*lastReportText);
        error = report.publish();
    }
    return error;
}

void MainWindow::saveReport() {
    wxFileDialog dialog(this, "Save Report", "", "comparison-report.txt",
                        "Text files (*.txt)|*.txt|All files|*", wxFD_SAVE);
    if (dialog.ShowModal() != wxID_OK) {
        return;
    }
    const wxString path = dialog.GetPath();
    const std::string error = saveReportTo(path.utf8_string());
    if (!error.empty()) {
        wxMessageBox(wxString::FromUTF8(error)
                         + "\n\nReports never replace an existing file. Choose a new name.",
                     "Report not saved", wxOK | wxICON_WARNING, this);
        return;
    }
    SetStatusText("Report saved to " + path);
}

void MainWindow::clear() {
    originalZone->clear();
    checkZone->clear();
    filesChanged();
}

// A result no longer applies once either file changes.
void MainWindow::filesChanged() {
    banner->Hide();
    details->SetValue(detailsPlaceholder);
    lastReportText.reset();
    saveButton->Disable();
    originalZone->hideFingerprint();
    checkZone->hideFingerprint();
    compareButton->Enable(!originalZone->path().empty() && !checkZone->path().empty());
    SetStatusText(readyStatus);
    banner->GetParent()->Layout();
}

// Locks the controls while the worker thread runs so the files can't change.
void MainWindow::setBusy(bool busy) {
    originalZone->Enable(!busy);
    checkZone->Enable(!busy);
    clearButton->Enable(!busy);
    compareButton->Enable(!busy);
    saveButton->Enable(!busy && lastReportText.has_value());
    if (busy) {
        spinner->Start();
    } else {
        spinner->Stop();
    }
}

void MainWindow::showBanner(const wxString& message, const wxColour& colour) {
    banner->SetBackgroundColour(colour);
    bannerText->SetLabel(message);
    // Wrap long messages to the page width minus the page and banner margins.
    bannerText->Wrap(banner->GetParent()->GetClientSize().GetWidth() - FromDIP(56));
    banner->Show();
    banner->GetParent()->Layout();
    banner->Refresh();
}

void MainWindow::showProblem(const wxString& message) {
    details->SetValue(detailsPlaceholder);
    lastReportText.reset();
    saveButton->Disable();
    showBanner(message, problemOrange);
    SetStatusText(readyStatus);
}
