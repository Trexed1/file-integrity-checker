#include "main_window.hpp"

#include "drop_zone.hpp"
#include "report_format.hpp"

namespace {

const wxColour identicalGreen(40, 150, 70);
const wxColour differentRed(200, 45, 45);
const wxColour problemOrange(215, 120, 20);
const wxString detailsPlaceholder = "Byte-by-byte details will appear here.";

} // namespace

MainWindow::MainWindow()
    : wxFrame(nullptr, wxID_ANY, "File Integrity Checker") {
    auto* content = new wxPanel(this);

    originalZone = new DropZone(content, "Trusted original");
    checkZone = new DropZone(content, "File to check");
    for (DropZone* zone : {originalZone, checkZone}) {
        zone->onChange = [this] { filesChanged(); };
        zone->onProblem = [this](const wxString& message) { showProblem(message); };
    }

    auto* clearButton = new wxButton(content, wxID_ANY, "Clear");
    compareButton = new wxButton(content, wxID_ANY, "Compare");
    compareButton->SetDefault(); // Return presses Compare.
    compareButton->Disable();
    clearButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { clear(); });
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
    buttons->Add(compareButton);

    auto* page = new wxBoxSizer(wxVERTICAL);
    page->Add(zones, 0, wxEXPAND | wxALL, 16);
    page->Add(buttons, 0, wxEXPAND | wxLEFT | wxRIGHT, 16);
    page->Add(banner, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 16);
    page->Add(details, 1, wxEXPAND | wxALL, 16);
    content->SetSizer(page);

    SetMinSize(FromDIP(wxSize(720, 560)));
    SetSize(FromDIP(wxSize(820, 640)));
    Centre();
}

void MainWindow::compare() {
    if (originalZone->path().empty() || checkZone->path().empty()) {
        return;
    }
    // Small files finish instantly. The busy cursor covers very large ones.
    wxBusyCursor busy;
    const ComparisonReport report = describeComparison(originalZone->path(), checkZone->path());
    if (!report.result.error.empty()) {
        showProblem(wxString::FromUTF8(report.result.error));
        return;
    }
    details->SetValue(wxString::FromUTF8(report.text));
    const bool identical = report.result.identical();
    showBanner(wxString::FromUTF8(oneLineSummary(report)), identical ? identicalGreen : differentRed);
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
    compareButton->Enable(!originalZone->path().empty() && !checkZone->path().empty());
    banner->GetParent()->Layout();
}

void MainWindow::showBanner(const wxString& message, const wxColour& colour) {
    banner->SetBackgroundColour(colour);
    bannerText->SetLabel(message);
    banner->Show();
    banner->GetParent()->Layout();
    banner->Refresh();
}

void MainWindow::showProblem(const wxString& message) {
    details->SetValue(detailsPlaceholder);
    showBanner(message, problemOrange);
}
