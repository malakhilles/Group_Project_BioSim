// consoleUI.cpp
// Implements the screens of the game and the surgery loop.
// Messages shown to the player are bilingual: "English 中文".
// Talks to: main.cpp (calls us), Surgery (decides the rules), inputUtil (safe input), glossary.

#include "consoleUI.h"
#include "inputUtil.h"
#include "glossary.h"      // openGlossary(): Iris's glossary menu
#include "patient.h"       // Patient::getTotal(): surgeries completed
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

using namespace std;

// Small helper

// Prints a divider line between parts of a screen. `static` = only this file can use it.
static void printLine() {
    cout << "------------------------------------------------------------\n";
}

// prints text and indents every new line, so the Chinese line sits under the English one
// Used by most screens below; `const string&` passes the text without copying it.
static void printIndented(const string& text, const string& indent) {
    for (char c : text) {
        cout << c;
        if (c == '\n') {
            cout << indent;
        }
    }
    cout << "\n";
}

// Menu screens

// Title screen, shown once when the game starts. Called by main().
void showWelcome() {
    cout << "\n============================================================\n";
    cout << "            BioSim OR 生醫手術模擬器\n";
    cout << "============================================================\n";
    cout << "You are the surgeon. Read each step, choose wisely,\n";
    cout << "and keep your patient alive.\n";
    cout << "你是主刀醫師。仔細閱讀每個步驟，做出正確選擇，讓病人平安度過手術。\n";
}

// Main menu with the "surgeries completed" counter (static Patient::getTotal()).
// Called by main() at the start of every loop of the do/while menu.
void showMenu() {
    cout << "\n========== MAIN MENU 主選單 ==========\n";
    cout << "Surgeries completed 已完成手術: " << Patient::getTotal() << "\n\n";
    cout << "[1] Start a random surgery 開始隨機手術\n";
    cout << "[2] Glossary 術語表\n";
    cout << "[3] Exit 離開\n";
    cout << "Choose: ";
}

// Goodbye message when the player picks [3] Exit. Called by main().
void showGoodbye() {
    cout << "\nThank you for playing BioSim OR! 感謝遊玩 BioSim OR！\n";
}

// Surgery screens

// Pre-op briefing: patient, complaint, tips and the 5-step map. Called by playSurgery().
// `const Surgery&` = reads the surgery without copying or changing it.
void showBriefing(const Surgery& s) {
    const CaseInfo& info = s.getInfo();

    cout << "\n========== PRE-OP BRIEFING 術前簡報 ==========\n";
    cout << "Surgery 手術: " << info.title << "\n";
    cout << "Patient 病人: " << info.name << ", " << info.age << "\n\n";
    printIndented(info.complaint, "");

    cout << "\nTips 提示:\n";
    for (size_t i = 0; i < info.tips.size(); ++i) {
        cout << "  " << (i + 1) << ". ";
        printIndented(info.tips[i], "     ");
    }

    cout << "\nSurgical map 手術流程:\n";
    for (size_t i = 0; i < info.stepMap.size(); ++i) {
        cout << "  " << info.stepMap[i] << "\n";
    }
}

// Operating room screen: vitals monitor, "Step n/5", the question and its 3 choices.
// Called by playSurgery() before every answer.
void showStep(const Surgery& s) {
    const SurgeryStep& step = s.currentStep();

    cout << "\n========== OPERATING ROOM 手術室 ==========\n";
    cout << "Patient 病人: " << s.getInfo().name
         << "   Step 步驟 " << s.stepNumber() << "/" << s.stepCount()
         << "   Hints left 剩餘提示: " << s.getPatient().getHintsLeft() << "\n";
    printLine();
    cout << s.getPatient().getVitals();      // Malak's operator<< prints the monitor
    printLine();

    cout << "[" << step.getId() << "] " << step.getTitle() << "\n";
    printIndented(step.getScenario(), "");

    if (!step.getAscii().empty()) {
        cout << step.getAscii() << "\n";
    }

    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << "[" << (i + 1) << "] ";
        printIndented(step.getOption(i).text, " ");   // the Chinese line already starts with 3 spaces
    }

    cout << "\nChoose 1-3, H = hint 提示, G = glossary 術語表: ";
}

// Shows the result of an answer: CORRECT / MISTAKE / FATAL, the feedback and any complication.
// Called by playSurgery() right after submit(); reads the StepResult that Surgery sent back.
void showFeedback(const StepResult& result) {
    cout << "\n";
    printLine();

    if (result.outcome == OUT_CORRECT) {
        cout << "[CORRECT 正確]\n";
    }
    else if (result.outcome == OUT_FATAL) {
        cout << "[FATAL 致命]\n";
    }
    else {
        cout << "[MISTAKE 失誤]\n";
    }

    printIndented(result.option->feedback, "");

    if (!result.option->complication.empty() && result.outcome != OUT_FATAL) {
        cout << "Complication 併發症: " << result.option->complication << "\n";
    }

    if (result.outcome == OUT_RETRY) {
        cout << "Try this step again. 請重新選擇這一步。\n";
    }
    else if (result.outcome == OUT_ADVANCE) {
        cout << "The surgery moves on. 手術繼續進行下一步。\n";
    }
    printLine();
}

// Red alert screen when the patient dies, with the cause. Called by playSurgery().
void showRedAlert(const Surgery& s) {
    cout << "\n\033[31m";                        // red text (if the terminal supports it)
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    cout << "!!!            RED ALERT 紅色警報                         !!!\n";
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    cout << "\033[0m";                           // back to normal color
    cout << "The patient did not survive. 病人沒有撐過手術。\n";
    cout << "Cause 原因: " << s.getFailReason() << "\n";
}

// Post-op report: grade, mistakes, complications, final vitals and what to remember.
// Called at the end of playSurgery(); not const, because finalize() updates the counter.
void showSummary(Surgery& s) {
    s.finalize();                                // counts this surgery (only once)

    const Patient& patient = s.getPatient();
    const CaseInfo& info = s.getInfo();

    cout << "\n========== POST-OP REPORT 術後報告 ==========\n";
    cout << "Surgery 手術: " << info.title << "\n";
    cout << "Patient 病人: " << info.name << "\n";
    cout << "Outcome 結果: "
         << (s.isFailed() ? "FAILED 手術失敗" : "SUCCESS 手術成功") << "\n";
    cout << "Grade 評分: " << s.grade() << "\n";
    cout << "Mistakes 失誤次數: " << patient.getErrorCount() << "\n";

    cout << "\nComplications 併發症:\n";
    const vector<string>& complications = patient.getComplications();
    if (complications.empty()) {
        cout << "  None 無\n";
    }
    for (size_t i = 0; i < complications.size(); ++i) {
        cout << "  - " << complications[i] << "\n";
    }

    cout << "\nFinal vital signs 最終生命徵象:\n";
    cout << patient.getVitals();

    cout << "\nWhat to remember 學習重點:\n";
    for (size_t i = 0; i < info.takeaways.size(); ++i) {
        cout << "  " << (i + 1) << ". ";
        printIndented(info.takeaways[i], "     ");
    }

    cout << "\nSurgeries completed 已完成手術: " << Patient::getTotal() << "\n";
    waitEnter();
}

// Reading the player's answer

// returns '1', '2', '3', 'h' or 'g', throws std::out_of_range for anything else
// Called by playSurgery(); getValidInput<char>() from inputUtil checks the input first.
char readChoice() {
    char c = getValidInput<char>();
    c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    if ((c >= '1' && c <= '3') || c == 'h' || c == 'g') {
        return c;
    }
    throw out_of_range("Invalid choice 無效的選擇");
}

// returns 1, 2 or 3, throws std::out_of_range for any other number
// Called by runHemostasis(); getValidInput<int>() from inputUtil checks the input first.
int readHemoChoice() {
    int choice = getValidInput<int>();
    if (choice < 1 || choice > 3) {
        throw out_of_range("Invalid choice 無效的選擇");
    }
    return choice;
}

// Running the game

// Emergency hemostasis. Calls itself again after every failed attempt (recursion).
// Surgery allows at most 3 attempts, so this goes at most 3 levels deep.
bool runHemostasis(Surgery& s) {
    cout << "\n!!! BLEEDING 出血 !!!  Emergency hemostasis 緊急止血 - attempt 第 "
         << s.hemoAttemptNumber() << "/3 次\n";
    cout << s.getPatient().getVitals();

    const vector<string>& options = hemostasisOptions();
    for (size_t i = 0; i < options.size(); ++i) {
        cout << "[" << (i + 1) << "] " << options[i] << "\n";
    }

    int choice = 0;
    while (true) {
        cout << "Choose 1-3: ";
        try {
            choice = readHemoChoice();
            break;
        }
        catch (const logic_error&) {               // bad input: ask again, do not stop the game
            cout << "Please enter 1, 2 or 3. 請輸入 1、2 或 3。\n";
        }
    }

    HemoOutcome outcome = s.hemostasisAttempt(choice);

    if (outcome == HEMO_CONTROLLED) {
        cout << "Bleeding controlled. 出血已控制。\n";
        return true;
    }
    if (outcome == HEMO_FAILED) {
        return false;
    }

    cout << "The bleeding continues! 出血持續！\n";
    return runHemostasis(s);                     // try again (recursion)
}

// The game loop: briefing, then while (!s.isOver()): show step -> read key -> submit -> feedback.
// Called by main(). Bad input is caught (try/catch) and `continue` shows the step again.
void playSurgery(Surgery& s) {
    s.begin();
    showBriefing(s);
    waitEnter();

    while (!s.isOver()) {
        showStep(s);

        char c;
        try {
            c = readChoice();
        }
        catch (const logic_error&) {               // bad input: show the step again
            cout << "Please enter 1, 2, 3, H or G. 請輸入 1、2、3、H 或 G。\n";
            continue;
        }

        // hint: not a mistake, stay on the step
        if (c == 'h') {
            if (s.hasHint()) {
                cout << "\nHINT 提示:\n";
                printIndented(s.takeHint(), "");
            }
            else {
                cout << "\nNo hints left. 沒有提示了。\n";
            }
            waitEnter();
            continue;
        }

        // glossary: not a mistake, stay on the step
        if (c == 'g') {
            openGlossary();
            continue;
        }

        StepResult result = s.submit(c - '1');   // '1'..'3' -> 0..2
        showFeedback(result);

        if (result.outcome == OUT_FATAL) {
            break;
        }

        if (result.needsHemostasis && !runHemostasis(s)) {
            break;                               // bleeding could not be stopped
        }

        waitEnter();
    }

    if (s.isFailed()) {
        showRedAlert(s);
    }
    showSummary(s);
}
