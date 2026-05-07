#pragma once

#include <string>
#include <vector>

#include "pharmacySystem.h"

struct InvoiceLineItem
{
    int medicineId;
    std::string medicineName;
    std::string category;
    int quantity;
    double unitPrice;
    double totalPrice;
};

struct InvoiceData
{
    int receiptId;
    std::string date;
    int customerId;
    std::string customerName;
    std::vector<InvoiceLineItem> items;
    double grandTotal;
};

class CashierService
{
public:
    CashierService();

    void ensureDataFiles();

    std::vector<Medicine> searchMedicinesByName(const std::string &name);
    bool getMedicineById(int id, Medicine &outMedicine);

    bool getCustomerById(int id, Customer &outCustomer);
    bool insertCustomer(const Customer &customer);
    bool updateCustomerBalance(int id, double newBalance);

    bool insertSale(const Sales &sale);
    bool updateMedicineQuantity(int id, int newQuantity);

    int getNextSaleId() const;
    std::string getCurrentDate() const;

    bool isMedicineExpired(const Medicine &medicine) const;
    bool isLowStock(const Medicine &medicine) const;

private:
    static void copyNameToArray(const std::string &name, char nameArr[50]);
    static bool parseDate(const std::string &value, int &day, int &month, int &year);
    static bool isExpiredDate(const std::string &expiryDate, const std::string &today);

    static bool openDataFile(const std::string &path, std::fstream &file);
    static void ensureFileInitialized(const std::string &path);
};
