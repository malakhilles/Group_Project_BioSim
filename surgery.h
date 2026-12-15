// surgery.h
// The Surgery module is the RULEBOOK of the game.
// It decides what happens when the player picks an option, but it never prints
// or reads anything (ConsoleUI does that). The only exception is the destructor,
// which prints a cleanup message (Bingo: Constructor & Destructor).
//
// Surgery is an abstract base class. The two real surgeries, InguinalHernia and
// AMI_PCI, inherit from it (Bingo bonus: inheritance + virtual).

#pragma once

#include <string>
#include <vector>
#include "patient.h"       // Patient (Iris)
#include "surgeryStep.h"   // Severity, Option, CaseInfo, SurgeryStep (not written yet)

// What happened after the player answered a step
enum Outcome {
    OUT_CORRECT,   // right answer, moved to the next step
    OUT_RETRY,     // wrong but not fatal, player stays on the same step
    OUT_ADVANCE,   // wrong but not fatal, mistake is logged and the player moves on
    OUT_FATAL      // the patient died, the surgery is over
};

// What happened after one emergency hemostasis attempt
enum HemoOutcome {
    HEMO_CONTROLLED,   // bleeding stopped, go back to the operating room
    HEMO_AGAIN,        // still bleeding, ask again
    HEMO_FAILED        // too many attempts or vitals crashed, the surgery failed
};

// The answer Surgery gives back to ConsoleUI after submit()
struct StepResult {
    Outcome outcome;
    const Option* option;    // the option the player picked, so ConsoleUI can show its feedback
    bool needsHemostasis;    // true = ConsoleUI must run the hemostasis screen next
};

class Surgery {
public:
    // ----- Lifecycle -----
    // The derived class passes its case info and steps up to this constructor
    Surgery(const CaseInfo& caseInfo, const std::vector<SurgeryStep>& caseSteps);
    virtual ~Surgery();                           // virtual so `delete basePtr` runs the right destructor

    Surgery(const Surgery&) = delete;             // non-copyable: copying would break the step pointers
    Surgery& operator=(const Surgery&) = delete;

    virtual std::string title() const = 0;        // pure virtual -> Surgery is abstract

    // ----- Stepping through the surgery -----
    void begin();                                 // points `current` at step 1
    const SurgeryStep& currentStep() const;       // the step the player is on now
    int stepNumber() const;                       // 1..5
    int stepCount() const;                        // 5

    // ----- Hints -----
    bool hasHint() const;                         // true if the patient still has hints left
    std::string takeHint();                       // uses one hint and returns its text ("" if none left)

    // ----- The rules -----
    StepResult submit(int idx);                   // the player picked option idx (0..2)
    HemoOutcome hemostasisAttempt(int choice);    // the player picked hemostasis option 1..3
    int hemoAttemptNumber() const;                // which attempt this is (1..3), for the screen

    // ----- Ending -----
    bool isOver() const;                          // failed, or walked past the last step
    bool isFailed() const;
    const std::string& getFailReason() const;
    char grade() const;                           // 'S', 'A', 'B' or 'F'
    void finalize();                              // adds 1 to the surgery counter, only once

    // ----- Read-only access for ConsoleUI -----
    const Patient& getPatient() const;
    const CaseInfo& getInfo() const;

private:
    bool checkFatal();                            // second safety net: did any vital cross its fatal limit?

    Patient patient;                              // composition: a Surgery has a Patient
    CaseInfo info;                                // name, age, complaint, tips, step map, takeaways
    std::vector<SurgeryStep> steps;               // the 5 steps from QuestionBank
    const SurgeryStep* current;                   // pointer to the step the player is on
    const SurgeryStep* endPtr;                    // one past the last step (like end() of a vector)
    bool failed;
    std::string failReason;
    int hemoAttempt;                              // 0 = not bleeding, 1..3 = hemostasis attempt number
    bool counted;                                 // guards finalize() so it only counts once
};

// ----- The two real surgeries -----
// Each one only has a constructor (which hands its data to Surgery) and title().

class InguinalHernia : public Surgery {
public:
    InguinalHernia();
    std::string title() const override;
};

class AMI_PCI : public Surgery {
public:
    AMI_PCI();
    std::string title() const override;
};
