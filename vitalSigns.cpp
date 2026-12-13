#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

void vitalSigns(){

    //Initalize required data for each new patient
    float systolicBP{0}; // in mm Hg
    float heartrate{0}; // in beats per minute
    float ox_satur{0}; // as a percentage; value range is [0,1]
    float total_BL{0};

    cout << "As part of procedure, we must measure your vitals\n\n" << endl;
    cout << "Measuring systolic blood pressure...\n\n" << endl;
    
    std::string systolicBP;
    std::getline(std::cin, systolicBP); // Safely grab the whole line from the user
    while (systolicBP < 0 || systolicBP > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        std::string systolicBP;
        std::getline(std::cin, systolicBP);
    }

    std::istringstream iss(systolicBP); // Load it into a stringstream to inspect/parse it

    if (systolicBP >= 90 && systolicBP <= 120){
        cout << "Patient's blood pressure is sufficient" << endl;
    }
    else if (systolicBP > 60 && systolicBP < 90){
        cout << "Patient is entering critical territory, We MUST act quick!" << endl;
    }
    else if (systolicBP <= 60){
        cout << "Patient is entering shock!" << endl;
    }

    std::string heartrate;
    std::getLine(std::cin, heartrate);
    while (heartrate < 30 || heartrate > 300){
        cout << "Error; Measured value is unrealistic. Please remeasure." << endl;
        std::string heartrate;
        std::getline(std::cin, heartrate);
    }

    std::istringstream iss(heartrate);

    



}