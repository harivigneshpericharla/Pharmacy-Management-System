#include "../include/Sale.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

Sale::Sale() { saleId = 0; customerId = 0; totalAmount = 0.0; }

Sale::Sale(int saleId, int customerId, vector<int> medIds,
           vector<int> qty, double total, string date, string status) {
    this->saleId      = saleId;
    this->customerId  = customerId;
    this->medicineIds = medIds;
    this->quantities  = qty;
    this->totalAmount = total;
    this->saleDate    = date;
    this->status      = status;
}

int Sale::getSaleId() const { return saleId; }
int Sale::getCustomerId() const { return customerId; }
vector<int> Sale::getMedicineIds() const { return medicineIds; }
vector<int> Sale::getQuantities() const { return quantities; }
double Sale::getTotalAmount() const { return totalAmount; }
string Sale::getSaleDate() const { return saleDate; }
string Sale::getStatus() const { return status; }

void Sale::returnSale() { status = "Returned"; }

void Sale::displaySale() const {
    cout << "-------------------------------------------\n";
    cout << "Sale ID     : " << saleId << endl;
    cout << "Customer ID : " << customerId << endl;
    cout << "Date        : " << saleDate << endl;
    cout << "Status      : " << status << endl;
    cout << "Items       : ";
    for (size_t i = 0; i < medicineIds.size(); i++) {
        cout << "Med#" << medicineIds[i] << " x" << quantities[i];
        if (i != medicineIds.size() - 1) cout << ", ";
    }
    cout << "\nTotal       : Rs. " << fixed << setprecision(2) << totalAmount << endl;
    cout << "-------------------------------------------\n";
}

string Sale::toFileString() const {
    stringstream ss;
    ss << saleId << "|" << customerId << "|";
    for (size_t i = 0; i < medicineIds.size(); i++) {
        ss << medicineIds[i];
        if (i != medicineIds.size() - 1) ss << ",";
    }
    ss << "|";
    for (size_t i = 0; i < quantities.size(); i++) {
        ss << quantities[i];
        if (i != quantities.size() - 1) ss << ",";
    }
    ss << "|" << totalAmount << "|" << saleDate << "|" << status;
    return ss.str();
}