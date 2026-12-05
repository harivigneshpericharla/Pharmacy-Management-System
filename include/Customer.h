#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

class Customer {
private:
    int customerId;
    string name;
    string phone;
    string email;

public:
    Customer();
    Customer(int id, string name, string phone, string email);

    int getCustomerId() const;
    string getName() const;
    string getPhone() const;
    string getEmail() const;

    void displayCustomer() const;
    string toFileString() const;
};

#endif