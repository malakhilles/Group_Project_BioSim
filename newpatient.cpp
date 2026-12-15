// newpatient.cpp

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <sstream>
#include <string>
#include "vitalSigns.h"
using namespace std;

void vitalSigns::getCase(){
   
    struct PatientCase{
        string name;
        int age;
        string description;
    };
    
    PatientCase case1 = {"John Doe", 45, "Patient with a long history of heavy lifting presents with a reducible bulge in the right groin that becomes more prominent when coughing or standing. Clinically diagnosed with an inguinal hernia (abdominal intestine protruding through a weak spot in the abdominal wall)."};
    PatientCase case2 = {"Jane Smith", 56, "Patient brought to ER with acute crushing chest pain and cold sweats. ECG shows ST-segment elevation in the anterior leads, diagnosing Acute Myocardial Infarction (AMI). Emergency Percutaneous Coronary Intervention (PCI) is required to advance a catheter retrogradely from a peripheral artery and deploy a stent."};
    PatientCase case3 = {"Bob Johnson", 67, "Patient presents with sudden onset of severe headache, nausea, and vomiting. CT scan reveals a subarachnoid hemorrhage (SAH) due to a ruptured cerebral aneurysm. Immediate neurosurgical intervention is necessary to prevent further bleeding and manage intracranial pressure."};

    int caseNum = rand() % 3 + 1; // Randomly select a case number between 1 and 3

    PatientCase selected;

    switch (caseNum) {
        case 1:
            selected = case1;
            break;

        case 2:
            selected = case2;
            break;

        case 3:
            selected = case3;
            break;

        default:
            cout << "Error: Invalid case number.";
            return;
    }

    name = selected.name;
    age = selected.age;

    cout << "Name: " << name << "\n\n";
    cout << "Age: " << age << "\n\n";
    cout << "Case " << caseNum << ": "
         << selected.description << endl;
    }
