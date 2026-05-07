#pragma once

#include <string>
#include <vector>

#include "pharmacySystem.h"

class AdminService
{
public:
    AdminService();

    void ensureDataFiles();

    bool addMedicine(const Medicine &medicine);
    bool addCustomer(const Customer &customer);

    bool getMedicineById(int id, Medicine &outMedicine);
    bool getCustomerById(int id, Customer &outCustomer);

    std::vector<Medicine> getMedicinesByName(const std::string &name);
    std::vector<Customer> getCustomersByName(const std::string &name);

    bool updateMedicineById(int id, const Medicine &medicine);
    bool updateCustomerById(int id, const Customer &customer);

    bool updateMedicineByName(const std::string &name, const Medicine &medicine);
    bool updateCustomerByName(const std::string &name, const Customer &customer);

    bool deleteMedicineById(int id);
    bool deleteCustomerById(int id);

    bool deleteMedicineByName(const std::string &name);
    bool deleteCustomerByName(const std::string &name);

    std::vector<Medicine> getAllMedicines();
    std::vector<Customer> getAllCustomers();

    std::vector<Medicine> getTopMedicines(int count);
    std::vector<Customer> getTopCustomers(int count);

private:
    static void copyNameToArray(const std::string &name, char nameArr[50]);
    static bool openDataFile(const std::string &path, std::fstream &file);
    static void ensureFileInitialized(const std::string &path);
};
