#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

void vitalSigns(){

    // initalize all data for each patient
    float systolicBP = 0.0;
    float heartRate = 0.0;
    float oxygenSat = 0.0;
    float cumulBL = 0.0;

    cout << "As part of procedure, we must measure your vitals\n\n" << endl;
    cout << "Measuring systolic blood pressure...\n\n" << endl;
    
    cout << "Please enter your systolic blood pressure (mmHg): ";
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
        cout << "Patient is entering shock!" << endl;
    }





}