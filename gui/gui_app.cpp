#include "main_window.hpp"

// Starts wxWidgets and opens the main window. Closing the window quits.
class FileIntegrityApp : public wxApp {
public:
    bool OnInit() override {
        auto* window = new MainWindow(); // wxWidgets deletes it when it closes.
        window->Show();
        window->Raise();
        return true;
    }
};

wxIMPLEMENT_APP(FileIntegrityApp);
