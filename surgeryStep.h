// surgeryStep.h
// The QUESTION BOOK of the game.
// It describes each surgery step: the question, the 3 choices, and what each
// choice does to the patient. It only stores data. It does not print, read
// input or apply any rules (surgery.cpp does that).

#pragma once

#include <string>
#include <vector>
#include <utility>
#include "vitalSigns.h"   // VitalDelta: the change in BP, HR, SpO2 and blood loss

// How bad a choice is
enum Severity { CORRECT, MINOR, MODERATE, FATAL };

// One of the 3 choices on a step
struct Option {
    std::string text;              // what the player reads
    Severity severity = CORRECT;   // correct, small mistake, big mistake or fatal
    VitalDelta delta;              // what it does to the patient
    std::string complication;      // logged in the report ("" = none)
    std::string feedback;          // message shown after choosing it
    bool retry = false;            // true = stay on this step, false = move on
};

// The patient and the briefing / report text for one surgery
struct CaseInfo {
    std::string title;
    std::string name;
    std::string complaint;
    int age = 0;
    std::vector<std::string> tips;        // 3 tips shown before the surgery
    std::vector<std::string> stepMap;     // the 5 steps in one line each
    std::vector<std::string> takeaways;   // what to learn, shown in the report
};

// One step of a surgery: a question with 3 choices
class SurgeryStep {
public:
    SurgeryStep(const std::string& id, const std::string& title,
                const std::string& scenario, const std::string& ascii,
                const std::string& hint,
                const Option& option1, const Option& option2, const Option& option3);

    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getScenario() const;
    const std::string& getAscii() const;
    const std::string& getHint() const;
    const Option& getOption(int index) const;   // index 0..2, throws std::out_of_range otherwise

private:
    std::string id;         // e.g. "H1" or "P3"
    std::string title;
    std::string scenario;   // the question
    std::string ascii;      // picture of the step
    std::string hint;
    Option options[3];
};

// Checks that every step has exactly one CORRECT choice (used by the tests)
bool validateSteps(const std::vector<SurgeryStep>& steps);

// ----- The actual content of the game -----
std::vector<SurgeryStep> buildHerniaSteps();
std::vector<SurgeryStep> buildPCISteps();
CaseInfo herniaCase();
CaseInfo pciCase();
const std::vector<std::string>& hemostasisOptions();
const std::vector<std::pair<std::string, std::string>>& glossary();
