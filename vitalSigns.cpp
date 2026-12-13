#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

// initalize all data for each patient
float systolicBP = 0.0;
float heartRate = 0.0;
float oxygenSat = 0.0;
float cumulBL = 0.0;

void vitalSigns(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {


    cout << "As part of procedure, we must measure your vitals\n\n" << endl;
    
    
    cout << "Measuring patient's systolic blood pressure (mmHg)... \n\n";
    cin >> systolicBP; // Safely grab the whole line from the user
    while (systolicBP < 0 || systolicBP > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> systolicBP;
    }

    istringstream iss1(systolicBP); // Load it into a stringstream to inspect/parse it

    if (systolicBP >= 90 && systolicBP <= 120){
        cout << "Patient's blood pressure is sufficient" << endl;
    }
    else if (systolicBP > 60 && systolicBP < 90){
        cout << "Patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (systolicBP <= 60){
        cout << "Patient is entering shock!" << endl;
    }

    cout << "Measuring patient's heart rate (bpm)... \n\n";
    cin >> heartRate;
    while (heartRate < 30 || heartRate > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        cin >> heartRate;
    }

    std::istringstream iss2(heartRate); // Load it into a stringstream to inspect/parse it

    if (heartRate >= 60 && heartRate <= 100){
        cout << "Patient's heart rate is sufficient" << endl;
    }
    else if (heartRate > 100 && heartRate < 120){
        cout << "Patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (heartRate >= 120){
        cout << "Patient is entering cardiac arrest!" << endl;
    }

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
        cout << "Patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (oxygenSat < 80){
        cout << "Patient may be undergoing severe hypoxic encephalopathy!" << endl;
    }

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
        cout << "Patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (cumulBL >= 1200){
        cout << "Patient is entering hypovolemic shock!" << endl;
    }

    







}
