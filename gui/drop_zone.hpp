#ifndef FILE_INTEGRITY_CHECKER_DROP_ZONE_HPP
#define FILE_INTEGRITY_CHECKER_DROP_ZONE_HPP

#include <wx/wx.h>

#include <functional>
#include <string>

// A box that accepts one file, either dragged in from Finder or picked with
// the Choose File button. It shows the file's name and size, and its SHA-256
// after a comparison. The dashed border turns solid while a file is dragged
// over it.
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

    // Shows a 64-digit SHA-256 on two lines, or a message when hashing failed.
    void showFingerprint(const std::string& digest, const std::string& error);
    void hideFingerprint();

    // The main window sets these to hear about new files and problems.
    std::function<void()> onChange;
    std::function<void(const wxString&)> onProblem;

private:
    void chooseFile();
    void paintBorder(wxPaintEvent& event);

    wxString title;
    wxStaticText* fileLabel;
    wxStaticText* sizeLabel;
    wxStaticText* fingerprintLabel;
    wxButton* chooseButton;
    std::string selectedPath;
    bool isHighlighted = false;
};

#endif
