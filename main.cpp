// main.cpp
// The LOBBY of the game: shows the main menu, creates a random surgery with new,
// hands it to ConsoleUI to play, and always deletes it afterwards.
// main never touches the steps or the vital signs.

#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include "consoleUI.h"
#include "inputUtil.h"
#include "glossary.h"
#include "patient.h"
using namespace std;

int main() {
#ifdef _WIN32
    // show Chinese text correctly, and allow colors (the red alert) in the Windows console
    SetConsoleOutputCP(CP_UTF8);
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode)) {
        SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif

    srand(static_cast<unsigned>(time(nullptr)));   // so the random case is different every time

    showWelcome();
    int choice = 0;

    do {
        showMenu();

        try {
            choice = getValidInput<int>();
        }
        catch (const runtime_error&) {             // input closed (Ctrl+Z / Ctrl+D): exit cleanly
            choice = 3;
            continue;
        }
        catch (const exception&) {                 // "abc", empty line, "1 2"...
            cout << "Invalid choice, please enter 1, 2 or 3. 無效的選擇，請輸入 1、2 或 3。\n";
            continue;
        }

        Surgery* s = nullptr;                      // declared outside the try, so delete always runs

        switch (choice) {
            case 1:
                if (getRandomCaseNumber() == 1) {
                    s = new InguinalHernia();
                }
                else {
                    s = new AMI_PCI();
                }
                break;

            case 2:
                openGlossary();
                break;

            case 3:
                showGoodbye();
                break;

            default:
                cout << "Invalid choice, please enter 1, 2 or 3. 無效的選擇，請輸入 1、2 或 3。\n";
                break;
        }

        if (s != nullptr) {
            try {
                playSurgery(*s);
            }
            catch (const exception& e) {
                cout << "\n" << e.what() << "\n";
            }
            delete s;                              // virtual destructor prints "[OR] cleanup complete"
            s = nullptr;
        }
    } while (choice != 3);

    return 0;
}
