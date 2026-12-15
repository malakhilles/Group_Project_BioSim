#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <sstream>
#include <string>
#include "vitalSigns.h"
using namespace std;

vitalSigns::vitalSigns() {
    systolicBP = 120.; // in mmHg
    heartRate = 70.; // in beats per minute (bpm)
    oxygenSat = 98.0; // in percentage
    cumulBL = 0.0; // in mL
}

void vitalSigns::getsysBP(float systolicBP){
    
    cout << "Measuring patient's systolic blood pressure (mmHg)... \n\n";
    cin >> systolicBP; // Safely grab the whole line from the user
    

    while (systolicBP < 0 || systolicBP > 300){
<<<<<<< HEAD
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> systolicBP; //change based on surgerystep functions
=======
        cout << "Error: Measured value is unrealistic. Please remeasure." << endl;
        cin >> systolicBP;
>>>>>>> e0b3674e640cc9f734c7bc93616daa53d4b96fde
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
    cin >> heartRate; //change based on surgerystep functions
   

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
    cin >> oxygenSat; //change based on surgerystep functions
    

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
    cin >> cumulBL; //change based on surgerystep functions

    while (cumulBL < 0 || cumulBL > 5000){
        cout << "Error: Measured value is unrealistic as human's have around 5 liters of blood. Please remeasure." << endl;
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
<<<<<<< HEAD
}    
=======
}
>>>>>>> e0b3674e640cc9f734c7bc93616daa53d4b96fde

void vitalSigns::measureVitals() {

    struct vitalDelta {
        float delta_systolicBP;
        float delta_heartRate;
        float delta_oxygenSat;
        float delta_cumulBL;
    };

    getCase();

    cout << "Measuring vitals...\n\n" << endl;
    
    getsysBP(systolicBP);
    getHR(heartRate);
    get_oxygenSat(oxygenSat);
    get_cumulBL(cumulBL);
   

}
