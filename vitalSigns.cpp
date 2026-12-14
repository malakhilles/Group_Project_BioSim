#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <sstream>
#include <string>
#include "vitalSigns.h"
using namespace std;

vitalSigns::vitalSigns() {
    systolicBP = 0.0;
    heartRate = 0.0;
    oxygenSat = 0.0;
    cumulBL = 0.0;
    age = 0;
}

void vitalSigns::getsysBP(float systolicBP){
    
    cout << "Measuring patient's systolic blood pressure (mmHg)... \n\n";
    cin >> systolicBP; // Safely grab the whole line from the user
    

    while (systolicBP < 0 || systolicBP > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> systolicBP;
    }

    if (systolicBP >= 90 && systolicBP <= 120){
        cout << "Patient's blood pressure is sufficient" << endl;
    }
    else if (systolicBP > 60 && systolicBP < 90){
        cout << "WARNING: patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (systolicBP <= 60){
        cout << "Patient is entering shock!" << endl;
    }
    this->systolicBP = systolicBP;
}

void vitalSigns::getHR(float heartRate){

    cout << "Measuring patient's heart rate (bpm)... \n\n";
    cin >> heartRate;
   

    while (heartRate < 30 || heartRate > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> heartRate;
    }

    if (heartRate >= 60 && heartRate <= 100){
        cout << "Patient's heart rate is sufficient" << endl;
    }
    else if (heartRate > 100 && heartRate < 120){
        cout << "WARNING: patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (heartRate >= 120){
        cout << "Patient is entering cardiac arrest!" << endl;
    }
     this->heartRate = heartRate;
}

void vitalSigns::get_oxygenSat(float oxygenSat){

    cout << "OKAY, now let's obtain the patient's oxygen saturation level (SpO2)... \n\n";
    cin >> oxygenSat;
    

    while (oxygenSat < 0 || oxygenSat > 100){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> oxygenSat;
    }

    if (oxygenSat >= 93 && oxygenSat <= 100){
        cout << "Patient's oxygen saturation level is sufficient" << endl;
    }
    else if (oxygenSat >= 80 && oxygenSat < 92){
        cout << "WARNING: patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (oxygenSat < 80){
        cout << "Patient may be undergoing severe hypoxic encephalopathy!" << endl;
    }
    this->oxygenSat = oxygenSat;
}

void vitalSigns::get_cumulBL(float cumulBL){

    cout << "SHOOT! THE PATIENT IS COVERED IN BLOOD! HOW MUCH BLOOD DID THEY LOSE?" << endl;
    cin >> cumulBL;

    while (cumulBL < 0 || cumulBL > 5000){
        cout << "Error; Measured value is unrealistic as human's have around 5 liters of blood. Please remeasure." << endl;
        cin >> cumulBL;
    }

    if (cumulBL >= 0 && cumulBL <= 500){
        cout << "Phew. Patient's blood loss is manageable." << endl;
    }
    else if (cumulBL > 500 && cumulBL < 1200){
        cout << "WARNING: patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (cumulBL >= 1200){
        cout << "Patient is entering hypovolemic shock!" << endl;
    }

    this->cumulBL = cumulBL;
}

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
    

void vitalSigns::measureVitals() {

    struct vitalDelta {
        float delta_systolicBP;
        float delta_heartRate;
        float delta_oxygenSat;
        float delta_cumulBL;
    };

    getCase();

    cout << "As part of procedure, we must measure your vitals\n\n" << endl;
    
    getsysBP(systolicBP);
    getHR(heartRate);
    get_oxygenSat(oxygenSat);
    get_cumulBL(cumulBL);
   

}
