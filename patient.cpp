// patient.cpp
// Iris Feng, B14508012
// Part 1: the random patient cases (one case for each surgery).
// Part 2: the Patient class. Every function that changes the patient returns *this,
// so the calls can be chained. VitalSigns handles all printing and input.

#include <iostream>    // for cout, endl
#include <cstdlib>     // for rand
#include <string>
#include <stdexcept>   // for out_of_range
#include "patient.h"
using namespace std;

// Random patient cases
// case 1 = inguinal hernia, case 2 = AMI - PCI
PatientCase getPatientCase(int caseNum){

    PatientCase case1 = {"John Doe", 45, "Patient with a long history of heavy lifting presents with a reducible bulge in the right groin that becomes more prominent when coughing or standing. Clinically diagnosed with an inguinal hernia (abdominal intestine protruding through a weak spot in the abdominal wall).\n病人長期搬重物，右側腹股溝有可以推回去的腫塊，咳嗽或站立時更明顯。臨床診斷為腹股溝疝氣（腸子從腹壁的薄弱處突出）。"};
    PatientCase case2 = {"Jane Smith", 56, "Patient brought to ER with acute crushing chest pain and cold sweats. ECG shows ST-segment elevation in the anterior leads, diagnosing Acute Myocardial Infarction (AMI). Emergency Percutaneous Coronary Intervention (PCI) is required to advance a catheter retrogradely from a peripheral artery and deploy a stent.\n病人因急性壓迫性胸痛和冒冷汗被送到急診。心電圖顯示前壁導程 ST 段上升，診斷為急性心肌梗塞（AMI），需要緊急經皮冠狀動脈介入治療（PCI），從周邊動脈逆行送入導管並放置支架。"};

    switch (caseNum) {
        case 1:
            return case1;

        case 2:
            return case2;

        default:
            throw out_of_range("Error: Invalid case number.");
    }
}

// picks case 1 or 2 at random (main.cpp should call srand(time(nullptr)) once at the start)
int getRandomCaseNumber(){
    return rand() % 2 + 1; // Randomly select a case number between 1 and 2
}

// picks a random case, stores its name and age in vitalSigns and prints it
void vitalSigns::getCase(){

    int caseNum = getRandomCaseNumber();
    PatientCase selected = getPatientCase(caseNum);

    name = selected.name;
    age = selected.age;

    cout << "Name: " << name << "\n\n";
    cout << "Age: " << age << "\n\n";
    cout << "Case " << caseNum << ": "
         << selected.description << endl;
}

// The Patient Class: every function that changes the patient returns *this, so the calls can be chained.
// total number of surgeries finished, defined here once and not in the header
int Patient::totalSurgeries = 0;

// vitals is not in the initializer list, so the default constructor of vitalSigns runs
Patient::Patient(const string& patientName, int patientAge, const string& patientComplaint)
    : name{ patientName }, complaint{ patientComplaint }, age{ patientAge } {
}

// applies the change of an option to the vital signs, vitalSigns does the math
Patient& Patient::applyChange(const VitalDelta& delta) {
    this->vitals += delta;
    return *this;
}

// moves the vital signs back toward normal by a percentage
Patient& Patient::stabilize(int percent) {
    this->vitals.stabilize(percent);
    return *this;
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
        return *this;
    }

    for (size_t i = 0; i < complications.size(); ++i) {
        if (complications[i] == comp) {
            return *this;
        }
    }

    complications.push_back(comp);
    return *this;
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

// the non-const version lets other code call the functions of vitalSigns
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
