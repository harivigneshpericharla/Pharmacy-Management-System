#ifndef PHARMACYSYSTEM_H
#define PHARMACYSYSTEM_H

#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include "Medicine.h"
#include "Customer.h"
#include "Sale.h"
#include "Prescription.h"

using namespace std;

class PharmacySystem {
private:
    vector<Medicine> medicines;
    vector<Customer> customers;
    vector<Sale> sales;
    vector<Prescription> prescriptions;

    // DSA: HashMap for O(1) lookups
    unordered_map<int, int> medicineIndexById;
    unordered_map<int, int> customerIndexById;

    // DSA: Priority queue for expiry alerts (min-heap on expiry)
    struct ExpiryCompare {
        int dateKey(const string& date) const {
            if (date.size() != 10 || date[2] != '-' || date[5] != '-')
                return 99999999;
            try {
                int day = stoi(date.substr(0, 2));
                int month = stoi(date.substr(3, 2));
                int year = stoi(date.substr(6, 4));
                if (day < 1 || day > 31 || month < 1 || month > 12)
                    return 99999999;
                return year * 10000 + month * 100 + day;
            } catch (...) {
                return 99999999;
            }
        }

        bool operator()(const Medicine& a, const Medicine& b) const {
            return dateKey(a.getExpiryDate()) > dateKey(b.getExpiryDate());
        }
    };
    priority_queue<Medicine, vector<Medicine>, ExpiryCompare> expiryAlertQueue;

    int nextMedicineId;
    int nextCustomerId;
    int nextSaleId;
    int nextPrescriptionId;

    string medicineFile  = "data/medicine.txt";
    string customerFile  = "data/customer.txt";
    string saleFile      = "data/sales.txt";

public:
    PharmacySystem();

    // Data persistence
    void loadData();
    void saveData();
    void loadMedicines();
    void loadCustomers();
    void loadSales();

    // DSA: binary search over sorted-by-name medicine list
    int binarySearchMedicineByName(const string& name) const;

    // Lookups (HashMap accelerated)
    Medicine* findMedicineById(int id);
    Customer* findCustomerById(int id);
    Sale* findSaleById(int id);

    // Medicine management
    void addMedicine();
    void viewMedicines();
    void searchMedicine();
    void updateStock();
    void removeMedicine();
    void checkExpiryAlerts();

    // Customer management
    void registerCustomer();
    void viewCustomers();

    // Sales
    void sellMedicine();
    void viewSales();
    void returnSale();

    // Prescriptions (FIFO Queue)
    void addPrescription();
    void processNextPrescription();
    void viewPendingPrescriptions();

    // Menus
    void displayMainMenu();
    void run();
};

#endif