#include "drop_zone.hpp"

#include <wx/dnd.h>
#include <wx/filename.h>

namespace {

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

} // namespace

DropZone::DropZone(wxWindow* parent, const wxString& title)
    : wxPanel(parent), title(title) {
    auto* heading = new wxStaticText(this, wxID_ANY, title);
    heading->SetFont(heading->GetFont().Bold().Larger());
    fileLabel = new wxStaticText(this, wxID_ANY, "Drop a file here", wxDefaultPosition,
                                 wxDefaultSize, wxST_ELLIPSIZE_MIDDLE | wxALIGN_CENTRE_HORIZONTAL);
    auto* chooseButton = new wxButton(this, wxID_ANY, "Choose File...");
    chooseButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { chooseFile(); });

    auto* column = new wxBoxSizer(wxVERTICAL);
    column->AddStretchSpacer();
    column->Add(heading, 0, wxALIGN_CENTRE_HORIZONTAL | wxBOTTOM, 8);
    column->Add(fileLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);
    column->Add(chooseButton, 0, wxALIGN_CENTRE_HORIZONTAL);
    column->AddStretchSpacer();
    SetSizer(column);
    SetMinSize(FromDIP(wxSize(300, 170)));

    SetDropTarget(new ZoneDropTarget(this)); // The panel takes ownership.
    Bind(wxEVT_PAINT, &DropZone::paintBorder, this);
}

void DropZone::clear() {
    selectedPath.clear();
    fileLabel->SetLabel("Drop a file here");
    fileLabel->SetToolTip("");
}

bool DropZone::acceptFiles(const wxArrayString& paths) {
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
    Layout();
    onChange();
    return true;
}

void DropZone::setHighlighted(bool highlighted) {
    isHighlighted = highlighted;
    Refresh();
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

void DropZone::paintBorder(wxPaintEvent&) {
    wxPaintDC dc(this);
    const wxColour colour = isHighlighted ? wxColour(0, 122, 255) : wxColour(150, 150, 150);
    dc.SetPen(wxPen(colour, FromDIP(2), isHighlighted ? wxPENSTYLE_SOLID : wxPENSTYLE_SHORT_DASH));
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRoundedRectangle(wxRect(GetClientSize()).Deflate(FromDIP(2)), FromDIP(10));
}
