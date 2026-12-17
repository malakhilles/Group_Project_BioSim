#ifndef VITALSIGNS_H
#define VITALSIGNS_H

#include <iostream>
#include <string>

// the change one option makes to the patient's vitals
// (moved here from measureVitals() so the whole game can use it)
struct VitalDelta {
    float delta_systolicBP = 0; // in mmHg
    float delta_heartRate = 0; // in beats per minute (bpm)
    float delta_oxygenSat = 0; // in percentage
    float delta_cumulBL = 0; // in mL
};

class vitalSigns {
    private:
        float systolicBP;
        float heartRate;
        float oxygenSat;
        float cumulBL;

        void clamp(); // keeps every value in a realistic range
    public:
        std::string name;
        int age;
        vitalSigns();
        vitalSigns(float systolicBP, float heartRate, float oxygenSat, float cumulBL);

        void getsysBP(float systolicBP);
        void getHR(float heartRate);
        void get_oxygenSat(float oxygenSat);
        void get_cumulBL(float cumulBL);
        void measureVitals();
        void getCase();

        // read the current vitals (const: they do not change anything)
        float getSystolicBP() const;
        float getHeartRate() const;
        float getOxygenSat() const;
        float getCumulBL() const;

        // apply the change of an option to the vitals
        vitalSigns& operator+=(const VitalDelta& delta);
        vitalSigns& operator-=(const VitalDelta& delta);
        void stabilize(int percent);

        // check the vitals against the warning and fatal limits
        bool isWarning() const;
        bool isFatal() const;

        // prints the vital signs monitor: cout << vitals;
        friend std::ostream& operator<<(std::ostream& out, const vitalSigns& vitals);
};

#endif
