#include "../include/Customer.h"
#include <iostream>
#include <sstream>

Customer::Customer() { customerId = 0; }

Customer::Customer(int id, string name, string phone, string email) {
    customerId = id;
    this->name  = name;
    this->phone = phone;
    this->email = email;
}

int Customer::getCustomerId() const { return customerId; }
string Customer::getName() const { return name; }
string Customer::getPhone() const { return phone; }
string Customer::getEmail() const { return email; }

void Customer::displayCustomer() const {
    cout << "-------------------------------------------\n";
    cout << "Customer ID : " << customerId << endl;
    cout << "Name        : " << name << endl;
    cout << "Phone       : " << phone << endl;
    cout << "Email       : " << email << endl;
    cout << "-------------------------------------------\n";
}

string Customer::toFileString() const {
    stringstream ss;
    ss << customerId << "|" << name << "|" << phone << "|" << email;
    return ss.str();
}