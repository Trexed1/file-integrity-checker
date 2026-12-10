// Automated checks for the desktop window. Run with: sh tests/run_gui_tests.sh
//
// The test builds the real MainWindow without showing it, offers files to the
// drop zones the same way a drag and drop does, presses the buttons with real
// button events, and reads what the window displays. Real dragging from
// Finder and the file dialogs still need a person at the screen.

#include "drop_zone.hpp"
#include "main_window.hpp"

#include <wx/activityindicator.h>
#include <wx/filename.h>

#include <chrono>
#include <cstdio>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

int passed = 0;
int failed = 0;

void check(bool ok, const std::string& what) {
    std::printf("%s  %s\n", ok ? "PASS" : "FAIL", what.c_str());
    ok ? ++passed : ++failed;
}

std::string readAll(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    std::ostringstream text;
    text << file.rdbuf();
    return text.str();
}

void writeAll(const std::string& path, const std::string& bytes) {
    std::ofstream(path, std::ios::binary) << bytes;
}

// The controls the test needs, found by walking the window's children.
struct Controls {
    DropZone* original = nullptr;
    DropZone* check = nullptr;
    wxButton* compare = nullptr;
    wxButton* clear = nullptr;
    wxButton* save = nullptr;
    wxActivityIndicator* spinner = nullptr;
    wxPanel* banner = nullptr;
    wxStaticText* bannerText = nullptr;
    wxTextCtrl* details = nullptr;
};

Controls findControls(wxFrame* window) {
    Controls found;
    wxWindow* page = nullptr;
    for (wxWindow* child : window->GetChildren()) {
        if (dynamic_cast<wxPanel*>(child)) {
            page = child;
            break;
        }
    }
    for (wxWindow* child : page->GetChildren()) {
        if (auto* zone = dynamic_cast<DropZone*>(child)) {
            (found.original ? found.check : found.original) = zone;
        } else if (auto* button = dynamic_cast<wxButton*>(child)) {
            const wxString label = button->GetLabel();
            if (label == "Compare") {
                found.compare = button;
            } else if (label == "Clear") {
                found.clear = button;
            } else {
                found.save = button;
            }
        } else if (auto* spinner = dynamic_cast<wxActivityIndicator*>(child)) {
            found.spinner = spinner;
        } else if (auto* details = dynamic_cast<wxTextCtrl*>(child)) {
            found.details = details;
        } else if (auto* panel = dynamic_cast<wxPanel*>(child)) {
            found.banner = panel;
            found.bannerText = dynamic_cast<wxStaticText*>(panel->GetChildren().front());
        }
    }
    return found;
}

// The SHA-256 text a zone shows, or an empty string when it shows none.
std::string shownFingerprint(DropZone* zone) {
    for (wxWindow* child : zone->GetChildren()) {
        auto* label = dynamic_cast<wxStaticText*>(child);
        if (label && label->IsShown() && label->GetLabel().StartsWith("SHA-256")) {
            return label->GetLabel().utf8_string();
        }
    }
    return "";
}

void press(wxButton* button) {
    wxCommandEvent event(wxEVT_BUTTON, button->GetId());
    event.SetEventObject(button);
    button->ProcessWindowEvent(event);
}

bool offer(DropZone* zone, const std::vector<std::string>& paths) {
    wxArrayString list;
    for (const std::string& path : paths) {
        list.Add(wxString::FromUTF8(path));
    }
    return zone->acceptFiles(list);
}

// Lets the event loop run until the comparison result arrives.
// Returns how many times the loop handled events while waiting.
long waitForResult(const Controls& c) {
    long turns = 0;
    const auto start = std::chrono::steady_clock::now();
    while (!c.banner->IsShown()
           && std::chrono::steady_clock::now() - start < std::chrono::seconds(60)) {
        wxTheApp->Yield(true);
        wxMilliSleep(5);
        ++turns;
    }
    return turns;
}

std::string banner(const Controls& c) {
    return c.bannerText->GetLabel().utf8_string();
}

bool bannerColour(const Controls& c, unsigned char red, unsigned char green, unsigned char blue) {
    return c.banner->GetBackgroundColour() == wxColour(red, green, blue);
}

std::string twoLineFingerprint(const std::string& path) {
    const std::string digest = hashFile(path).digest;
    return "SHA-256\n" + digest.substr(0, 32) + "\n" + digest.substr(32);
}

} // namespace

class GuiTestApp : public wxApp {
public:
    bool OnInit() override {
        // Start the checks once the event loop is running.
        CallAfter([this] { runChecks(); });
        return true;
    }

    int OnExit() override {
        return failed == 0 ? 0 : 1;
    }

private:
    void runChecks() {
        const std::string work = wxFileName::CreateTempFileName("fic-gui").utf8_string();
        wxRemoveFile(wxString::FromUTF8(work));
        wxMkdir(wxString::FromUTF8(work));
        makeTestFiles(work);

        auto* window = new MainWindow();
        const Controls c = findControls(window);
        check(c.original && c.check && c.compare && c.clear && c.save && c.spinner && c.banner
                  && c.details,
              "window has two zones, three buttons, a spinner, a banner, and details");
        check(!c.compare->IsEnabled() && !c.save->IsEnabled(), "Compare and Save Report start disabled");
        check(window->saveReportTo(work + "/early.txt") == "Compare two files before saving a report.",
              "saving before any comparison is refused");

        check(!offer(c.original, {"examples/text"}) && bannerColour(c, 215, 120, 20),
              "a folder is rejected with an orange banner: " + banner(c));
        check(!offer(c.original, {"examples/text/original.txt", "examples/text/modified.txt"}),
              "two files at once are rejected: " + banner(c));
        check(!offer(c.original, {"examples/text/missing.txt"}), "a missing file is rejected: " + banner(c));

        struct Case {
            std::string original;
            std::string check;
            std::string expectedBanner;
            bool identical;
        };
        const std::vector<Case> cases = {
            {"examples/text/original.txt", "examples/text/modified.txt",
             "Different: 1 changed byte, 1 flipped bit, first at offset 5.", false},
            {"examples/bmp/original.bmp", "examples/bmp/modified.bmp",
             "Different: 1 changed byte, 1 flipped bit, first at offset 56.", false},
            {"examples/json/original.json", "examples/json/modified.json",
             "Different: 1 changed byte, 1 flipped bit, first at offset 33.", false},
            {"examples/wav/original.wav", "examples/wav/modified.wav",
             "Different: 1 changed byte, 2 flipped bits, first at offset 44.", false},
            {"examples/text/original.txt", "examples/text/identical.txt",
             "Identical: every byte matches.", true},
            {"examples/text/original.txt", "examples/text/extended.txt",
             "Different: 4 extra trailing bytes from offset 8.", false},
            {"examples/edge-cases/empty.txt", "examples/edge-cases/empty.bin",
             "Identical: every byte matches.", true},
            {work + "/trusted copy.txt", work + "/file to check.txt",
             "Different: 1 changed byte, 1 flipped bit, first at offset 5.", false},
            {work + "/many-a.bin", work + "/many-b.bin",
             "Different: 31 changed bytes, 248 flipped bits, first at offset 7, and 3 extra "
             "trailing bytes from offset 10240.", false},
        };
        int number = 0;
        for (const Case& test : cases) {
            const std::string name = wxFileName(wxString::FromUTF8(test.check)).GetFullName().utf8_string();
            press(c.clear);
            offer(c.original, {test.original});
            const bool waitsForSecondFile = !c.compare->IsEnabled();
            offer(c.check, {test.check});
            check(waitsForSecondFile && c.compare->IsEnabled(), name + ": Compare enables only with both files");

            press(c.compare);
            check(!c.original->IsEnabled() && !c.clear->IsEnabled() && !offer(c.check, {test.original}),
                  name + ": controls are locked while comparing");
            waitForResult(c);
            check(banner(c) == test.expectedBanner, name + ": banner says \"" + banner(c) + "\"");
            check(test.identical ? bannerColour(c, 40, 150, 70) : bannerColour(c, 200, 45, 45),
                  name + (test.identical ? ": banner is green" : ": banner is red"));

            const ComparisonReport expected = describeComparison(test.original, test.check);
            check(c.details->GetValue().utf8_string() == expected.text,
                  name + ": details match the terminal program's text");
            check(shownFingerprint(c.original) == twoLineFingerprint(test.original)
                      && shownFingerprint(c.check) == twoLineFingerprint(test.check),
                  name + ": both SHA-256 values are shown");

            const std::string reportPath = work + "/report-" + std::to_string(++number) + ".txt";
            check(c.save->IsEnabled() && window->saveReportTo(reportPath).empty()
                      && readAll(reportPath) == expected.text,
                  name + ": Save Report writes the same text");
        }
        check(window->saveReportTo(work + "/report-1.txt").find("File exists") != std::string::npos,
              "Save Report refuses to replace an existing file");

        offer(c.check, {"examples/text/identical.txt"});
        check(!c.banner->IsShown() && !c.save->IsEnabled() && shownFingerprint(c.original).empty(),
              "choosing a new file clears the old result");
        press(c.clear);
        check(c.original->path().empty() && c.check->path().empty() && !c.compare->IsEnabled(),
              "Clear empties both zones");

        writeAll(work + "/vanishing.txt", "mode=on\n");
        offer(c.original, {"examples/text/original.txt"});
        offer(c.check, {work + "/vanishing.txt"});
        wxRemoveFile(wxString::FromUTF8(work + "/vanishing.txt"));
        press(c.compare);
        waitForResult(c);
        check(bannerColour(c, 215, 120, 20) && c.original->IsEnabled(),
              "a file deleted before Compare gives an orange banner: " + banner(c));

        press(c.clear);
        offer(c.original, {work + "/big-a.bin"});
        offer(c.check, {work + "/big-b.bin"});
        press(c.compare);
        const bool spinning = c.spinner->IsRunning();
        const long turns = waitForResult(c);
        check(spinning && !c.spinner->IsRunning(), "the spinner runs only while comparing");
        check(turns > 5, "the window kept handling events during a 64 MB comparison ("
                             + std::to_string(turns) + " turns)");
        window->Destroy();

        auto* closing = new MainWindow();
        const Controls second = findControls(closing);
        offer(second.original, {work + "/big-a.bin"});
        offer(second.check, {work + "/big-b.bin"});
        press(second.compare);
        closing->Close();
        for (int i = 0; i < 100; ++i) {
            wxTheApp->Yield(true);
            wxMilliSleep(5);
        }
        check(true, "closing the window during a comparison does not crash");

        wxFileName::Rmdir(wxString::FromUTF8(work), wxPATH_RMDIR_RECURSIVE);
        std::printf("\n%d passed, %d failed, %d total\n", passed, failed, passed + failed);
        ExitMainLoop();
    }

    static void makeTestFiles(const std::string& work) {
        writeAll(work + "/trusted copy.txt", "mode=on\n");
        writeAll(work + "/file to check.txt", "mode=On\n");

        std::string many(10240, '\0');
        writeAll(work + "/many-a.bin", many);
        for (std::size_t offset = 7; offset < 9300; offset += 300) {
            many[offset] = '\xFF';
        }
        writeAll(work + "/many-b.bin", many + "xyz");

        std::mt19937 random(240);
        std::string big(64 * 1024 * 1024, '\0');
        for (char& byte : big) {
            byte = static_cast<char>(random());
        }
        writeAll(work + "/big-a.bin", big);
        big[big.size() - 100] ^= 1;
        writeAll(work + "/big-b.bin", big);
    }
};

wxIMPLEMENT_APP(GuiTestApp);
