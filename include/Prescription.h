#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <string>
using namespace std;

class Prescription {
private:
    int prescriptionId;
    int customerId;
    string doctorName;
    string medicineName;
    string instructions;
    string status;     // "Pending" / "Dispensed"

public:
    Prescription();
    Prescription(int id, int customerId, string doctor,
                 string medicine, string instr, string status);

    int getPrescriptionId() const;
    int getCustomerId() const;
    string getDoctorName() const;
    string getMedicineName() const;
    string getInstructions() const;
    string getStatus() const;

    void dispense();
    void displayPrescription() const;
};

#endif