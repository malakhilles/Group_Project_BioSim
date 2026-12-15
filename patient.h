// patient.h
// Declares the Patient class, which stores a patient's profile, a vitalSigns object (composition),
// complication log, remaining hints and error counts, plus a static counter of the surgeries performed.

#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <vector>
#include "vitalSigns.h"

using namespace std;

class Patient {
public:
      // how serious a wrong choice was
      enum Severity { CORRECT, MINOR, MODERATE, FATAL };

      // builds a patient with a profile, the vital signs start as the default vitalSigns opject
      Patient(const std::string& patientName, int patientAge, const std::sting& patientComplaint);

      // these functions return *this so the calls can be chained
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
