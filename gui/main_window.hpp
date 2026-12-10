#ifndef FILE_INTEGRITY_CHECKER_MAIN_WINDOW_HPP
#define FILE_INTEGRITY_CHECKER_MAIN_WINDOW_HPP

#include <wx/wx.h>

class DropZone;

// Two drop zones, Clear and Compare buttons, a colored result banner, and the
// same detail text the terminal prints.
class MainWindow : public wxFrame {
public:
    MainWindow();

private:
    void compare();
    void clear();
    void filesChanged();
    void showBanner(const wxString& message, const wxColour& colour);
    void showProblem(const wxString& message);

    DropZone* originalZone;
    DropZone* checkZone;
    wxButton* compareButton;
    wxPanel* banner;
    wxStaticText* bannerText;
    wxTextCtrl* details;
};

#endif
