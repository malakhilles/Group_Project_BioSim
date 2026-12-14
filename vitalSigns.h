#ifndef VITALSIGNS_H
#define VITALSIGNS_H

#include <string>

class vitalSigns {
    private:
        float systolicBP;
        float heartRate;
        float oxygenSat;
        float cumulBL;
    public:
        std::string name;
        int age;
        vitalSigns();

        void getsysBP(float systolicBP);
        void getHR(float heartRate);
        void get_oxygenSat(float oxygenSat);
        void get_cumulBL(float cumulBL);
        void measureVitals();
        void getCase();
};

#endif