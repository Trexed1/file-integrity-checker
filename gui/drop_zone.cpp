#include "drop_zone.hpp"

#include <wx/artprov.h>
#include <wx/dcgraph.h>
#include <wx/dnd.h>
#include <wx/filename.h>
#include <wx/settings.h>

namespace {

const wxString emptyLabel = "Drop a file here";

// wxWidgets calls these methods while a file is dragged over the zone.
class ZoneDropTarget : public wxFileDropTarget {
public:
    explicit ZoneDropTarget(DropZone* zone) : zone(zone) {}

    wxDragResult OnEnter(wxCoord, wxCoord, wxDragResult suggested) override {
        zone->setHighlighted(true);
        return suggested;
    }

    void OnLeave() override {
        zone->setHighlighted(false);
    }

    bool OnDropFiles(wxCoord, wxCoord, const wxArrayString& paths) override {
        zone->setHighlighted(false);
        return zone->acceptFiles(paths);
    }

private:
    DropZone* zone;
};

// "1 byte", "102 bytes", or "1,644 bytes".
wxString sizeText(const wxString& path) {
    const wxULongLong size = wxFileName::GetSize(path);
    if (size == wxInvalidSize) {
        return "";
    }
    wxString digits = size.ToString();
    for (int i = static_cast<int>(digits.length()) - 3; i > 0; i -= 3) {
        digits.insert(i, ",");
    }
    return digits + (size == 1 ? " byte" : " bytes");
}

} // namespace

DropZone::DropZone(wxWindow* parent, const wxString& title)
    : wxPanel(parent), title(title) {
    auto* icon = new wxStaticBitmap(
        this, wxID_ANY, wxArtProvider::GetBitmapBundle(wxART_NORMAL_FILE, wxART_OTHER, wxSize(32, 32)));
    auto* heading = new wxStaticText(this, wxID_ANY, title);
    heading->SetFont(heading->GetFont().Bold().Larger());

    const long centred = wxALIGN_CENTRE_HORIZONTAL | wxST_NO_AUTORESIZE;
    fileLabel = new wxStaticText(this, wxID_ANY, emptyLabel, wxDefaultPosition, wxDefaultSize,
                                 centred | wxST_ELLIPSIZE_MIDDLE);
    sizeLabel = new wxStaticText(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, centred);
    sizeLabel->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT));
    fingerprintLabel = new wxStaticText(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, centred);
    fingerprintLabel->SetFont(wxFontInfo(10).Family(wxFONTFAMILY_TELETYPE));
    fingerprintLabel->Hide();

    chooseButton = new wxButton(this, wxID_ANY, "Choose File...");
    chooseButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { chooseFile(); });

    auto* column = new wxBoxSizer(wxVERTICAL);
    column->AddStretchSpacer();
    column->Add(icon, 0, wxALIGN_CENTRE_HORIZONTAL | wxBOTTOM, 6);
    column->Add(heading, 0, wxALIGN_CENTRE_HORIZONTAL | wxBOTTOM, 6);
    column->Add(fileLabel, 0, wxEXPAND | wxLEFT | wxRIGHT, 14);
    column->Add(sizeLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 14);
    column->Add(fingerprintLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 14);
    column->Add(chooseButton, 0, wxALIGN_CENTRE_HORIZONTAL);
    column->AddStretchSpacer();
    SetSizer(column);
    SetMinSize(FromDIP(wxSize(320, 230)));

    SetDropTarget(new ZoneDropTarget(this)); // The panel takes ownership.
    Bind(wxEVT_PAINT, &DropZone::paintBorder, this);
}

void DropZone::clear() {
    selectedPath.clear();
    fileLabel->SetLabel(emptyLabel);
    fileLabel->UnsetToolTip();
    sizeLabel->SetLabel("");
    hideFingerprint();
}

bool DropZone::acceptFiles(const wxArrayString& paths) {
    if (!IsEnabled()) {
        return false; // A comparison is running.
    }
    if (paths.size() != 1) {
        onProblem("Drop one file at a time into " + title + ".");
        return false;
    }
    const wxString& path = paths[0];
    if (wxDirExists(path)) {
        onProblem(wxFileName(path).GetFullName() + " is a folder. Choose a single file.");
        return false;
    }
    if (!wxFileExists(path)) {
        onProblem(path + " does not exist.");
        return false;
    }
    selectedPath = path.utf8_string();
    fileLabel->SetLabel(wxFileName(path).GetFullName());
    fileLabel->SetToolTip(path);
    sizeLabel->SetLabel(sizeText(path));
    hideFingerprint();
    onChange();
    return true;
}

void DropZone::setHighlighted(bool highlighted) {
    isHighlighted = highlighted;
    Refresh();
}

void DropZone::showFingerprint(const std::string& digest, const std::string& error) {
    if (error.empty()) {
        // Two lines of 32 digits fit the zone and stay easy to read aloud.
        fingerprintLabel->SetLabel("SHA-256\n" + digest.substr(0, 32) + "\n" + digest.substr(32));
        fingerprintLabel->SetToolTip(digest);
    } else {
        fingerprintLabel->SetLabel("SHA-256 unavailable: " + wxString::FromUTF8(error));
        fingerprintLabel->UnsetToolTip();
    }
    fingerprintLabel->Show();
    GetParent()->Layout();
    Layout();
}

void DropZone::hideFingerprint() {
    fingerprintLabel->SetLabel("");
    fingerprintLabel->Hide();
    GetParent()->Layout();
    Layout();
}

void DropZone::chooseFile() {
    wxFileDialog dialog(this, title, "", "", wxFileSelectorDefaultWildcardStr,
                        wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (dialog.ShowModal() == wxID_OK) {
        wxArrayString paths;
        paths.Add(dialog.GetPath());
        acceptFiles(paths);
    }
}

// Draws the rounded border. System colors keep it readable in light and dark mode.
void DropZone::paintBorder(wxPaintEvent&) {
    wxPaintDC paintDC(this);
    wxGCDC dc(paintDC); // Smooth, anti-aliased edges.
    const wxColour accent = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
    const wxColour grey = wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT);
    const wxColour border = isHighlighted ? accent : grey;
    dc.SetPen(wxPen(border, FromDIP(2), isHighlighted ? wxPENSTYLE_SOLID : wxPENSTYLE_SHORT_DASH));
    if (isHighlighted) {
        dc.SetBrush(wxBrush(wxColour(accent.Red(), accent.Green(), accent.Blue(), 40)));
    } else {
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
    }
    dc.DrawRoundedRectangle(wxRect(GetClientSize()).Deflate(FromDIP(2)), FromDIP(12));
}
