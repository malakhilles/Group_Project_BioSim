// patient.cpp
// Implements the Patient class. Every function that changes the patient returns *this,
// so the calls can be chained. VitalSigns handles all printing and input.

#include "patient.h"

using namespace std;

// total number of surgeries finished, defined here once and not in the header
int Patient::totalSurgeries = 0;

// vitals is not in the initializer list, so the default constructor of vitalSigns runs
Patient::Patient(const string& patientName, int patientAge, const string& patientComplaint)
    : name{ patientName }, complaint{ patientComplaint }, age{ patientAge } {
} 

// asks for the vital signs, then copies the name and age of the case that vitalSigns picked
Patient& Patient::measureVitals() {
    vitals.measureVitals();
    name = vitals.name;
    age = vitals.age;
    return *this;
}

// logs a complication, but ignores empty text and complications that are already logged
Patient& Patient::addComplication(const string& comp) {
    if (comp.empty()) {
        return *this
    }

    for (size_t i = 0; i < complications.size(); ++i) {
    if (complications [i] == comp) {
        return *this;
    }
  }

// counts one error, and counts it as a moderate error too if the severity is MODERATE
Patient& Patient::recordError(Severity sev) {
    ++this->errorCount;
    if (sev == MODERATE) {
        ++this->moderateCount;
    }
    return *this;
}

// uses one hint, the number of hints left never goes below 0
Patient& Patient::useHint() {
    if (hintsLeft > 0) {
        --hintsLeft;
    }
    return *this;
}

// the non-const version lets other code call the funcitons of vitalSigns
vitalSigns& Patient::getVitals() {
    return vitals;
}

const vitalSigns& Patient::getVitals() const {
    return vitals;
}

const string& Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

const string& Patient::getComplaint() const {
    return complaint;
}

const vector<string>& Patient::getComplications() const {
    return complications;
}

int Patient::getHintsLeft() const {
    return hintsLeft;
}

int Patient::getErrorCount() const {
    return errorCount;
}

int Patient::getModerateCount() const {
    return moderateCount;
}

// adds one to the number of surgeries finished by all patients
void Patient::recordSurgery() {
    ++totalSurgeries;
}

// returns the number of surgeries finished by all patients
int Patient::getTotal() {
    return totalSurgeries;
}
