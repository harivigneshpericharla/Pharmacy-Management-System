#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>
using namespace std;

class Medicine {
private:
    int medicineId;
    string name;
    string category;
    string manufacturer;
    double price;
    int quantity;
    string expiryDate;   // format: DD-MM-YYYY

public:
    Medicine();
    Medicine(int id, string name, string category,
             string manufacturer, double price,
             int quantity, string expiry);

    int getMedicineId() const;
    string getName() const;
    string getCategory() const;
    string getManufacturer() const;
    double getPrice() const;
    int getQuantity() const;
    string getExpiryDate() const;

    void setQuantity(int q);
    void setPrice(double p);

    void displayMedicine() const;
    string toFileString() const;
    bool isExpiringSoon() const;   // within 30 days
};

#endif