#include "../include/Prescription.h"
#include <iostream>

Prescription::Prescription() { prescriptionId = 0; customerId = 0; }

Prescription::Prescription(int id, int customerId, string doctor,
                           string medicine, string instr, string status) {
    this->prescriptionId = id;
    this->customerId     = customerId;
    this->doctorName     = doctor;
    this->medicineName   = medicine;
    this->instructions   = instr;
    this->status         = status;
}

int Prescription::getPrescriptionId() const { return prescriptionId; }
int Prescription::getCustomerId() const { return customerId; }
string Prescription::getDoctorName() const { return doctorName; }
string Prescription::getMedicineName() const { return medicineName; }
string Prescription::getInstructions() const { return instructions; }
string Prescription::getStatus() const { return status; }

void Prescription::dispense() { status = "Dispensed"; }

void Prescription::displayPrescription() const {
    cout << "-------------------------------------------\n";
    cout << "Prescription ID : " << prescriptionId << endl;
    cout << "Customer ID     : " << customerId << endl;
    cout << "Doctor          : " << doctorName << endl;
    cout << "Medicine        : " << medicineName << endl;
    cout << "Instructions    : " << instructions << endl;
    cout << "Status          : " << status << endl;
    cout << "-------------------------------------------\n";
}