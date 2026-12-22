// patient.h
// Iris Feng, B14508012
// Declares the Patient class, which stores a patient's profile, a vitalSigns object (composition),
// complication log, remaining hints and error counts, plus a static counter of the surgeries performed.
// Also declares the random patient cases: one case for each surgery.

#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <vector>
#include "vitalSigns.h"
#include "surgeryStep.h"    // Severity (how serious a wrong choice was) is shared with the surgery steps

using namespace std;

// one patient case: who the patient is and why they need surgery
struct PatientCase {
      std::string name;
      int age;
      std::string description;
};

// returns case 1 (inguinal hernia) or case 2 (AMI - PCI)
PatientCase getPatientCase(int caseNum);

// picks case 1 or 2 at random, so the player gets a random surgery
int getRandomCaseNumber();

class Patient {
public:
      // builds a patient with a profile, the vital signs start as the default vitalSigns object
      Patient(const std::string& patientName, int patientAge, const std::string& patientComplaint);

      // these functions return *this so the calls can be chained
      Patient& applyChange(const VitalDelta& delta);
      Patient& stabilize(int percent);
      Patient& measureVitals();
      Patient& addComplication(const std::string& comp);
      Patient& recordError(Severity sev);
      Patient& useHint();

      // getters, the const ones only read the data
      vitalSigns& getVitals();
      const vitalSigns& getVitals() const;
      const std::string& getName() const;
      int getAge() const;
      const std::string& getComplaint() const;
      const std::vector<std::string>& getComplications() const;
      int getHintsLeft() const;
      int getErrorCount() const;
      int getModerateCount() const;

      // static functions, they belong to the class instead of one patient
      static void recordSurgery();
      static int getTotal();

private:
      std::string name;
      std::string complaint;
      int age;
      vitalSigns vitals;                         // composition, a patient has a vitalSigns object
      std::vector<std::string> complications;    // each complication is only logged once
      int hintsLeft{ 2 };
      int errorCount{ 0 };
      int moderateCount{ 0 };

      static int totalSurgeries;                  // shared by all patients, defined in patient.cpp
};

#endif
