#ifndef FILE_INTEGRITY_CHECKER_DROP_ZONE_HPP
#define FILE_INTEGRITY_CHECKER_DROP_ZONE_HPP

#include <wx/wx.h>

#include <functional>
#include <string>

// A box that accepts one file, either dragged in from Finder or picked with
// the Choose File button. It draws a dashed border that turns blue while a
// file is dragged over it.
class DropZone : public wxPanel {
public:
    DropZone(wxWindow* parent, const wxString& title);

    // The chosen file's path as UTF-8, or an empty string when none is chosen.
    const std::string& path() const { return selectedPath; }
    void clear();

    // Keeps the file if exactly one existing regular file is offered.
    // Returns false and calls onProblem otherwise.
    bool acceptFiles(const wxArrayString& paths);
    void setHighlighted(bool highlighted);

    // The main window sets these to hear about new files and problems.
    std::function<void()> onChange;
    std::function<void(const wxString&)> onProblem;

private:
    void chooseFile();
    void paintBorder(wxPaintEvent& event);

    wxString title;
    wxStaticText* fileLabel;
    std::string selectedPath;
    bool isHighlighted = false;
};

#endif
