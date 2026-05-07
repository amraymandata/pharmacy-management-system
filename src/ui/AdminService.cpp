#include "ui/AdminService.h"

#include "index.h"

#include <algorithm>
#include <cstring>
#include <fstream>

AdminService::AdminService() = default;

void AdminService::ensureDataFiles()
{
    ensureFileInitialized("data/medicine.dat");
    ensureFileInitialized("data/customer.dat");
    ensureFileInitialized("data/sales.dat");
}

bool AdminService::addMedicine(const Medicine &medicine)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    int offset = 0;
    if (manager.searchByID(medicine.getMedicineID(), offset, 'M'))
    {
        return false;
    }

    manager.insertRecord(medicine, file, 'M');
    saveAllIndexes();
    return true;
}

bool AdminService::addCustomer(const Customer &customer)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    int offset = 0;
    if (manager.searchByID(customer.getCustomerID(), offset, 'C'))
    {
        return false;
    }

    manager.insertRecord(customer, file, 'C');
    saveAllIndexes();
    return true;
}

bool AdminService::getMedicineById(int id, Medicine &outMedicine)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'M'))
    {
        return false;
    }

    file.clear();
    file.seekg(offset, std::ios::beg);
    if (!file.good())
    {
        return false;
    }

    outMedicine.Read(file);
    return true;
}

bool AdminService::getCustomerById(int id, Customer &outCustomer)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'C'))
    {
        return false;
    }

    file.clear();
    file.seekg(offset, std::ios::beg);
    if (!file.good())
    {
        return false;
    }

    outCustomer.Read(file);
    return true;
}

std::vector<Medicine> AdminService::getMedicinesByName(const std::string &name)
{
    std::vector<Medicine> results;
    if (name.empty())
    {
        return results;
    }

    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return results;
    }

    FileManager<Medicine> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);

    if (!manager.searchByName(nameArr, ids, 'M'))
    {
        return results;
    }

    for (int id : ids)
    {
        int offset = 0;
        if (!manager.searchByID(id, offset, 'M'))
        {
            continue;
        }

        file.clear();
        file.seekg(offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Medicine medicine;
        medicine.Read(file);
        results.push_back(medicine);
    }

    return results;
}

std::vector<Customer> AdminService::getCustomersByName(const std::string &name)
{
    std::vector<Customer> results;
    if (name.empty())
    {
        return results;
    }

    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return results;
    }

    FileManager<Customer> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);

    if (!manager.searchByName(nameArr, ids, 'C'))
    {
        return results;
    }

    for (int id : ids)
    {
        int offset = 0;
        if (!manager.searchByID(id, offset, 'C'))
        {
            continue;
        }

        file.clear();
        file.seekg(offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Customer customer;
        customer.Read(file);
        results.push_back(customer);
    }

    return results;
}

bool AdminService::updateMedicineById(int id, const Medicine &medicine)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'M'))
    {
        return false;
    }

    manager.updateByID(id, medicine, file, 'M');
    saveAllIndexes();
    return true;
}

bool AdminService::updateCustomerById(int id, const Customer &customer)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'C'))
    {
        return false;
    }

    manager.updateByID(id, customer, file, 'C');
    saveAllIndexes();
    return true;
}

bool AdminService::updateMedicineByName(const std::string &name, const Medicine &medicine)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);
    if (!manager.searchByName(nameArr, ids, 'M'))
    {
        return false;
    }

    Medicine updated = medicine;
    updated.setMedicineID(ids.front());
    manager.updateByName(nameArr, updated, file, 'M');
    saveAllIndexes();
    return true;
}

bool AdminService::updateCustomerByName(const std::string &name, const Customer &customer)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);
    if (!manager.searchByName(nameArr, ids, 'C'))
    {
        return false;
    }

    Customer updated = customer;
    updated.setCustomerID(ids.front());
    manager.updateByName(nameArr, updated, file, 'C');
    saveAllIndexes();
    return true;
}

bool AdminService::deleteMedicineById(int id)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'M'))
    {
        return false;
    }

    manager.deleteByID(id, file, 'M');
    saveAllIndexes();
    return true;
}

bool AdminService::deleteCustomerById(int id)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    int offset = 0;
    if (!manager.searchByID(id, offset, 'C'))
    {
        return false;
    }

    manager.deleteByID(id, file, 'C');
    saveAllIndexes();
    return true;
}

bool AdminService::deleteMedicineByName(const std::string &name)
{
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return false;
    }

    FileManager<Medicine> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);
    if (!manager.searchByName(nameArr, ids, 'M'))
    {
        return false;
    }

    manager.deleteByName(nameArr, file, 'M');
    saveAllIndexes();
    return true;
}

bool AdminService::deleteCustomerByName(const std::string &name)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    std::vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);
    if (!manager.searchByName(nameArr, ids, 'C'))
    {
        return false;
    }

    manager.deleteByName(nameArr, file, 'C');
    saveAllIndexes();
    return true;
}

std::vector<Medicine> AdminService::getAllMedicines()
{
    std::vector<Medicine> results;
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return results;
    }

    for (const auto &entry : medicinePrimaryIndex)
    {
        file.clear();
        file.seekg(entry.offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Medicine medicine;
        medicine.Read(file);
        results.push_back(medicine);
    }

    return results;
}

std::vector<Customer> AdminService::getAllCustomers()
{
    std::vector<Customer> results;
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return results;
    }

    for (const auto &entry : customerPrimaryIndex)
    {
        file.clear();
        file.seekg(entry.offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Customer customer;
        customer.Read(file);
        results.push_back(customer);
    }

    return results;
}

std::vector<Medicine> AdminService::getTopMedicines(int count)
{
    std::vector<Medicine> results;
    std::fstream file;
    if (!openDataFile("data/medicine.dat", file))
    {
        return results;
    }

    int added = 0;
    for (const auto &entry : medicinePrimaryIndex)
    {
        if (added >= count)
        {
            break;
        }

        file.clear();
        file.seekg(entry.offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Medicine medicine;
        medicine.Read(file);
        results.push_back(medicine);
        added++;
    }

    return results;
}

std::vector<Customer> AdminService::getTopCustomers(int count)
{
    std::vector<Customer> results;
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return results;
    }

    int added = 0;
    for (const auto &entry : customerPrimaryIndex)
    {
        if (added >= count)
        {
            break;
        }

        file.clear();
        file.seekg(entry.offset, std::ios::beg);
        if (!file.good())
        {
            continue;
        }

        Customer customer;
        customer.Read(file);
        results.push_back(customer);
        added++;
    }

    return results;
}

void AdminService::copyNameToArray(const std::string &name, char nameArr[50])
{
    std::strncpy(nameArr, name.c_str(), 49);
    nameArr[49] = '\0';
}

bool AdminService::openDataFile(const std::string &path, std::fstream &file)
{
    ensureFileInitialized(path);
    file.open(path, std::ios::in | std::ios::out | std::ios::binary);
    return file.is_open();
}

void AdminService::ensureFileInitialized(const std::string &path)
{
    std::ifstream check(path, std::ios::binary | std::ios::ate);
    if (check.good())
    {
        if (check.tellg() >= static_cast<std::streamoff>(sizeof(int)))
        {
            return;
        }
    }

    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    int header = -1;
    out.write(reinterpret_cast<const char *>(&header), sizeof(header));
}
