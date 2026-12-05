#ifndef SALE_H
#define SALE_H

#include <string>
#include <vector>

class Sale {
private:
    int saleId;
    int customerId;
    std::vector<int> medicineIds;
    std::vector<int> quantities;
    double totalAmount;
    std::string saleDate;
    std::string status;

public:
    Sale();
    Sale(int saleId, int customerId, std::vector<int> medIds,
         std::vector<int> qty, double total, std::string date,
         std::string status);

    int getSaleId() const;
    int getCustomerId() const;
    std::vector<int> getMedicineIds() const;
    std::vector<int> getQuantities() const;
    double getTotalAmount() const;
    std::string getSaleDate() const;
    std::string getStatus() const;

    void returnSale();
    void displaySale() const;
    std::string toFileString() const;
};

#endif
