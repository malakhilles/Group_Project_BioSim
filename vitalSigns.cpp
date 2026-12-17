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

// starts the patient with the vitals of a case (e.g. a heart attack patient starts sicker)
vitalSigns::vitalSigns(float systolicBP, float heartRate, float oxygenSat, float cumulBL){
    this->systolicBP = systolicBP; // in mmHg
    this->heartRate = heartRate; // in beats per minute (bpm)
    this->oxygenSat = oxygenSat; // in percentage
    this->cumulBL = cumulBL; // in mL
    age = 0;
    clamp();
}

void vitalSigns::getsysBP(float systolicBP){
    
    cout << "Measuring patient's systolic blood pressure (mmHg)... \n\n";
    cin >> systolicBP; // Safely grab the whole line from the user
    

    while (systolicBP < 0 || systolicBP > 300){
        cout << "Error: Measured value is unrealistic. Please remeasure." << endl;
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
}

void vitalSigns::measureVitals() {

    // the vitalDelta struct moved to vitalSigns.h as VitalDelta

    getCase();

    cout << "Measuring vitals...\n\n" << endl;
    
    getsysBP(systolicBP);
    getHR(heartRate);
    get_oxygenSat(oxygenSat);
    get_cumulBL(cumulBL);


}

// keeps every value in a realistic range
void vitalSigns::clamp(){
    if (systolicBP < 0){
        systolicBP = 0;
    }
    else if (systolicBP > 250){
        systolicBP = 250;
    }

    if (heartRate < 0){
        heartRate = 0;
    }
    else if (heartRate > 250){
        heartRate = 250;
    }

    if (oxygenSat < 0){
        oxygenSat = 0;
    }
    else if (oxygenSat > 100){
        oxygenSat = 100;
    }

    if (cumulBL < 0){
        cumulBL = 0;
    }
}

float vitalSigns::getSystolicBP() const {
    return systolicBP; // in mmHg
}

float vitalSigns::getHeartRate() const {
    return heartRate; // in beats per minute (bpm)
}

float vitalSigns::getOxygenSat() const {
    return oxygenSat; // in percentage
}

float vitalSigns::getCumulBL() const {
    return cumulBL; // in mL
}

// adds the change of an option to the vitals (vitals += delta)
vitalSigns& vitalSigns::operator+=(const VitalDelta& delta){
    this->systolicBP += delta.delta_systolicBP;
    this->heartRate += delta.delta_heartRate;
    this->oxygenSat += delta.delta_oxygenSat;
    this->cumulBL += delta.delta_cumulBL;
    clamp();
    return *this;
}

// takes a change away from the vitals (vitals -= delta)
// blood loss is NOT changed: lost blood does not come back
vitalSigns& vitalSigns::operator-=(const VitalDelta& delta){
    this->systolicBP -= delta.delta_systolicBP;
    this->heartRate -= delta.delta_heartRate;
    this->oxygenSat -= delta.delta_oxygenSat;
    clamp();
    return *this;
}

// moves the vitals back toward normal (120 mmHg, 70 bpm, 98%) by a percentage
// e.g. stabilize(50): a heart rate of 150 goes halfway back to 70, so 110
void vitalSigns::stabilize(int percent){
    VitalDelta delta;
    delta.delta_systolicBP = (systolicBP - 120.0f) * percent / 100;
    delta.delta_heartRate = (heartRate - 70.0f) * percent / 100;
    delta.delta_oxygenSat = (oxygenSat - 98.0f) * percent / 100;
    *this -= delta;
}

// true if any vital is in the warning zone
bool vitalSigns::isWarning() const {
    return systolicBP < 90 || heartRate > 120 || heartRate < 50
        || oxygenSat < 92 || cumulBL > 500;
}

// true if any vital reached a deadly level: shock, cardiac arrest, hypoxia or hypovolemic shock
bool vitalSigns::isFatal() const {
    return systolicBP <= 60 || heartRate == 0 || heartRate > 180
        || oxygenSat < 80 || cumulBL > 1200;
}

// prints the vital signs monitor, with WARNING next to any value in the warning zone
ostream& operator<<(ostream& out, const vitalSigns& vitals){
    out << fixed << setprecision(0);
    out << "========== VITAL SIGNS MONITOR (生命徵象監視器) ==========" << endl;

    out << "Blood Pressure (血壓):    " << vitals.systolicBP << " mmHg";
    if (vitals.systolicBP < 90){
        out << "   WARNING";
    }
    out << endl;

    out << "Heart Rate (心率):        " << vitals.heartRate << " bpm";
    if (vitals.heartRate > 120 || vitals.heartRate < 50){
        out << "   WARNING";
    }
    out << endl;

    out << "SpO2 (血氧):              " << vitals.oxygenSat << " %";
    if (vitals.oxygenSat < 92){
        out << "   WARNING";
    }
    out << endl;

    out << "Blood Loss (失血量):      " << vitals.cumulBL << " mL";
    if (vitals.cumulBL > 500){
        out << "   WARNING";
    }
    out << endl;

    return out;
}
