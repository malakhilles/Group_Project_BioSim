// surgery.cpp
// Implements the Surgery rulebook. No cout/cin here, except the destructor message.
//
// Messages shown to the player are bilingual: "English 中文".
//
// The life of one surgery:
//   new InguinalHernia()       -> constructor stores the patient, case info and the 5 steps
//   begin()                    -> points `current` at step 1
//   while (!isOver()):
//       currentStep()          -> ConsoleUI shows the step
//       submit(idx)            -> the rules decide what happens
//       hemostasisAttempt(c)   -> only when submit() said needsHemostasis
//   grade(), finalize()        -> post-op report, surgery counter +1
//   delete s                   -> virtual destructor prints "[OR] cleanup complete"

#include "surgery.h"        // also brings in surgeryStep.h: buildHerniaSteps(), herniaCase(), ...
#include <iostream>
#include <stdexcept>

// =====================================================================
// Lifecycle
// =====================================================================

// Patient has no default constructor, so it MUST be built in the initializer list.
// We build it from the caseInfo parameter (not the `info` member) so the
// order of the members does not matter.
Surgery::Surgery(const CaseInfo& caseInfo, const std::vector<SurgeryStep>& caseSteps)
    : patient(caseInfo.name, caseInfo.age, caseInfo.complaint),
      info(caseInfo),
      steps(caseSteps),
      current(nullptr),      // set in begin(), once the vector will not move any more
      endPtr(nullptr),
      failed(false),
      failReason(),
      hemoAttempt(0),
      counted(false) {
}

// The only cout allowed in the engine (Bingo: destructor)
Surgery::~Surgery() {
    std::cout << "[OR] cleanup complete\n";
}

// Pointers into a vector break if the vector grows and reallocates.
// The vector is final by now, so it is safe to point into it.
void Surgery::begin() {
    if (steps.empty()) {
        throw std::logic_error("Surgery has no steps");
    }
    current = steps.data();                 // first step
    endPtr = steps.data() + steps.size();   // one past the last step
}

// =====================================================================
// Stepping
// =====================================================================

const SurgeryStep& Surgery::currentStep() const {
    if (current == nullptr || current == endPtr) {
        throw std::logic_error("There is no current step");
    }
    return *current;
}

// Pointer subtraction gives the index of the current step (Bingo: pointers)
int Surgery::stepNumber() const {
    if (current == nullptr) {
        return 0;
    }
    return static_cast<int>(current - steps.data()) + 1;
}

int Surgery::stepCount() const {
    return static_cast<int>(steps.size());
}

// =====================================================================
// Hints
// =====================================================================

bool Surgery::hasHint() const {
    return patient.getHintsLeft() > 0;
}

std::string Surgery::takeHint() {
    // STEP 1: no hints left -> return "". Asking for a hint is NOT an error,
    //         so recordError is not called.
    if (!hasHint()) {
        return "";
    }
    // STEP 2: use one hint
    patient.useHint();
    // STEP 3: give back the hint text of the step the player is on
    return currentStep().getHint();
}

// =====================================================================
// The rules
// =====================================================================

// Second safety net: even a "small" mistake can kill the patient if the
// vitals have been sliding for several steps.
bool Surgery::checkFatal() {
    if (patient.getVitals().isFatal()) {
        failed = true;
        failReason = "Vital signs reached a critical level 生命徵象達到危急程度";
        return true;
    }
    return false;
}

// The heart of the game. ConsoleUI calls this once per answer.
// idx is 0, 1 or 2 (ConsoleUI already turned '1'..'3' into 0..2).
StepResult Surgery::submit(int idx) {
    StepResult result{OUT_CORRECT, nullptr, false};

    // STEP 0 - Safety check: there must be a step to answer
    if (current == nullptr || isOver()) {
        throw std::logic_error("No step to answer");
    }

    // STEP 1 - Find the option the player picked.
    // getOption() throws std::out_of_range if idx is not 0..2,
    // and ConsoleUI catches that and asks again.
    const Option& opt = current->getOption(idx);
    result.option = &opt;

    // STEP 2 - CORRECT answer: apply the change, recover halfway, move on
    if (opt.severity == CORRECT) {
        patient.applyChange(opt.delta).stabilize(50);   // method chaining (return *this)
        if (checkFatal()) {
            result.outcome = OUT_FATAL;
            return result;
        }
        ++current;
        result.outcome = OUT_CORRECT;
        return result;
    }

    // STEP 3 - WRONG answer: count it, apply the change, log the complication.
    // Patient ignores empty or duplicate text, so retries do not double-log.
    patient.recordError(opt.severity)
           .applyChange(opt.delta)
           .addComplication(opt.complication);

    // STEP 4 - FATAL option: the surgery ends right here
    if (opt.severity == FATAL) {
        failed = true;
        failReason = opt.complication.empty() ? "Fatal surgical error 致命的手術錯誤" : opt.complication;
        result.outcome = OUT_FATAL;
        return result;
    }

    // STEP 5 - Second safety net: the vitals crossed a fatal limit
    if (checkFatal()) {
        result.outcome = OUT_FATAL;
        return result;
    }

    // STEP 6 - Bleeding? Then ConsoleUI must run emergency hemostasis next
    if (opt.delta.dBlood > 0) {
        result.needsHemostasis = true;
        hemoAttempt = 1;
    }

    // STEP 7 - Stay or move on (the "Retry" column of the data table)
    if (opt.retry) {
        result.outcome = OUT_RETRY;      // current does not move
    } else {
        ++current;
        result.outcome = OUT_ADVANCE;
    }
    return result;
}

// One emergency hemostasis attempt. ConsoleUI calls this again and again
// (recursively) until it gets HEMO_CONTROLLED or HEMO_FAILED.
HemoOutcome Surgery::hemostasisAttempt(int choice) {
    // STEP 0 - Safety check: only 1, 2 or 3 are valid (ConsoleUI asks again)
    if (choice < 1 || choice > 3) {
        throw std::out_of_range("Hemostasis choice must be 1, 2 or 3");
    }

    // STEP 1 - Choice 1: apply pressure and cauterize/ligate (the right answer)
    if (choice == 1) {
        patient.stabilize(30);
        hemoAttempt = 0;                 // no longer bleeding
        return HEMO_CONTROLLED;
    }

    // STEP 2 - Choice 2: ignore the bleeding
    if (choice == 2) {
        patient.applyChange(VitalDelta{-5, 0, 0, 100});
    }
    // STEP 3 - Choice 3: blindly clamp surrounding tissue
    else {
        patient.applyChange(VitalDelta{-10, 0, 0, 150});
    }

    // STEP 4 - Count the failed attempt
    ++hemoAttempt;

    // STEP 5 - Vitals crashed, or more than 3 attempts used up?
    // checkFatal() runs first so a vitals crash is always recorded.
    if (checkFatal() || hemoAttempt > 3) {
        failed = true;
        failReason = "Uncontrolled hemorrhage 無法控制的大出血";
        return HEMO_FAILED;
    }

    // STEP 6 - Still bleeding, the player gets another try
    return HEMO_AGAIN;
}

int Surgery::hemoAttemptNumber() const {
    return hemoAttempt;
}

// =====================================================================
// Ending
// =====================================================================

// Over when the patient died, or when current walked past the last step.
// (current == nullptr means begin() has not been called yet, so not over.)
bool Surgery::isOver() const {
    return failed || (current != nullptr && current == endPtr);
}

bool Surgery::isFailed() const {
    return failed;
}

const std::string& Surgery::getFailReason() const {
    return failReason;
}

char Surgery::grade() const {
    const VitalSigns& v = patient.getVitals();

    if (failed) {
        return 'F';
    }
    if (patient.getErrorCount() == 0 && v.getBloodLoss() < 100) {
        return 'S';
    }
    if (patient.getModerateCount() == 0 && patient.getErrorCount() <= 1 && !v.isWarning()) {
        return 'A';
    }
    return 'B';
}

// Counts the surgery exactly once, even if ConsoleUI calls finalize() twice
void Surgery::finalize() {
    if (counted) {
        return;
    }
    counted = true;
    Patient::recordSurgery();            // static: +1 for all patients
}

// =====================================================================
// Read-only access for ConsoleUI
// =====================================================================

const Patient& Surgery::getPatient() const {
    return patient;
}

const CaseInfo& Surgery::getInfo() const {
    return info;
}

// =====================================================================
// The two real surgeries
// =====================================================================
// They pass their data UP to the base constructor. They do not call a virtual
// function from inside Surgery's constructor, because that does not work in C++.

InguinalHernia::InguinalHernia()
    : Surgery(herniaCase(), buildHerniaSteps()) {
}

std::string InguinalHernia::title() const {
    return "Inguinal Hernia Repair";
}

AMI_PCI::AMI_PCI()
    : Surgery(pciCase(), buildPCISteps()) {
}

std::string AMI_PCI::title() const {
    return "AMI - PCI";
}
