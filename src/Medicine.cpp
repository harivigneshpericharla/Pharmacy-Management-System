#include "../include/Medicine.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

Medicine::Medicine() {
    medicineId = 0; price = 0.0; quantity = 0;
}

Medicine::Medicine(int id, string name, string category,
                   string manufacturer, double price,
                   int quantity, string expiry) {
    this->medicineId   = id;
    this->name         = name;
    this->category     = category;
    this->manufacturer = manufacturer;
    this->price        = price;
    this->quantity     = quantity;
    this->expiryDate   = expiry;
}

int Medicine::getMedicineId() const { return medicineId; }
string Medicine::getName() const { return name; }
string Medicine::getCategory() const { return category; }
string Medicine::getManufacturer() const { return manufacturer; }
double Medicine::getPrice() const { return price; }
int Medicine::getQuantity() const { return quantity; }
string Medicine::getExpiryDate() const { return expiryDate; }

void Medicine::setQuantity(int q) { quantity = q; }
void Medicine::setPrice(double p) { price = p; }

void Medicine::displayMedicine() const {
    cout << "-------------------------------------------\n";
    cout << "Medicine ID  : " << medicineId << endl;
    cout << "Name         : " << name << endl;
    cout << "Category     : " << category << endl;
    cout << "Manufacturer : " << manufacturer << endl;
    cout << "Price        : Rs. " << fixed << setprecision(2) << price << endl;
    cout << "Stock        : " << quantity << endl;
    cout << "Expiry Date  : " << expiryDate << endl;
    cout << "-------------------------------------------\n";
}

string Medicine::toFileString() const {
    stringstream ss;
    ss << medicineId << "|" << name << "|" << category << "|"
       << manufacturer << "|" << price << "|" << quantity << "|"
       << expiryDate;
    return ss.str();
}

// Returns true when the expiry date is between today and 30 days from today.
bool Medicine::isExpiringSoon() const {
    if (expiryDate.size() != 10 || expiryDate[2] != '-' || expiryDate[5] != '-')
        return false;

    try {
        int day = stoi(expiryDate.substr(0, 2));
        int month = stoi(expiryDate.substr(3, 2));
        int year = stoi(expiryDate.substr(6, 4));

        tm expiry = {};
        expiry.tm_mday = day;
        expiry.tm_mon = month - 1;
        expiry.tm_year = year - 1900;
        expiry.tm_hour = 12;
        expiry.tm_isdst = -1;
        time_t expiryTime = mktime(&expiry);
        if (expiryTime == static_cast<time_t>(-1)) return false;

        tm today = {};
        time_t now = time(nullptr);
        tm* localNow = localtime(&now);
        if (!localNow) return false;
        today = *localNow;
        today.tm_hour = 12;
        today.tm_min = 0;
        today.tm_sec = 0;
        today.tm_isdst = -1;
        time_t todayTime = mktime(&today);
        if (todayTime == static_cast<time_t>(-1)) return false;

        double daysUntilExpiry = difftime(expiryTime, todayTime) / (60 * 60 * 24);
        return daysUntilExpiry >= 0 && daysUntilExpiry <= 30;
    } catch (...) {
        return false;
    }
}
