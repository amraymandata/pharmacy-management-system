#include "ui/CashierService.h"

#include "index.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>

CashierService::CashierService() = default;

void CashierService::ensureDataFiles()
{
    ensureFileInitialized("data/medicine.dat");
    ensureFileInitialized("data/customer.dat");
    ensureFileInitialized("data/sales.dat");
}

std::vector<Medicine> CashierService::searchMedicinesByName(const std::string &name)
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

bool CashierService::getMedicineById(int id, Medicine &outMedicine)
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

bool CashierService::getCustomerById(int id, Customer &outCustomer)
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

bool CashierService::insertCustomer(const Customer &customer)
{
    std::fstream file;
    if (!openDataFile("data/customer.dat", file))
    {
        return false;
    }

    FileManager<Customer> manager;
    manager.insertRecord(customer, file, 'C');
    saveAllIndexes();
    return true;
}

bool CashierService::updateCustomerBalance(int id, double newBalance)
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

    Customer customer;
    customer.Read(file);
    customer.setBalance(newBalance);

    manager.updateByID(id, customer, file, 'C');
    saveAllIndexes();
    return true;
}

bool CashierService::insertSale(const Sales &sale)
{
    std::fstream file;
    if (!openDataFile("data/sales.dat", file))
    {
        return false;
    }

    FileManager<Sales> manager;
    manager.insertRecord(sale, file, 'S');
    saveAllIndexes();
    return true;
}

bool CashierService::updateMedicineQuantity(int id, int newQuantity)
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

    Medicine medicine;
    medicine.Read(file);
    medicine.setQuantity(newQuantity);

    if (newQuantity > 0)
    {
        manager.updateByID(id, medicine, file, 'M');
    }
    else
    {
        manager.deleteByID(id, file, 'M');
    }

    saveAllIndexes();
    return true;
}

int CashierService::getNextSaleId() const
{
    std::ifstream in("data/SalesPrimary.dat", std::ios::binary);
    if (!in.is_open())
    {
        return 1;
    }

    int maxId = 0;
    PrimaryIndex entry;
    while (in.read(reinterpret_cast<char *>(&entry), sizeof(entry)))
    {
        maxId = std::max(maxId, entry.id);
    }

    return maxId + 1;
}

std::string CashierService::getCurrentDate() const
{
    std::time_t now = std::time(nullptr);
    std::tm *ltm = std::localtime(&now);
    char date[11];
    std::snprintf(date, sizeof(date), "%02d/%02d/%04d", ltm->tm_mday, ltm->tm_mon + 1, ltm->tm_year + 1900);
    return std::string(date);
}

bool CashierService::isMedicineExpired(const Medicine &medicine) const
{
    return isExpiredDate(medicine.getExpiryDate(), getCurrentDate());
}

bool CashierService::isLowStock(const Medicine &medicine) const
{
    return medicine.getQuantity() <= 5;
}

void CashierService::copyNameToArray(const std::string &name, char nameArr[50])
{
    std::strncpy(nameArr, name.c_str(), 49);
    nameArr[49] = '\0';
}

bool CashierService::parseDate(const std::string &value, int &day, int &month, int &year)
{
    if (std::sscanf(value.c_str(), "%d/%d/%d", &day, &month, &year) == 3)
    {
        return true;
    }

    if (std::sscanf(value.c_str(), "%d-%d-%d", &year, &month, &day) == 3)
    {
        return true;
    }

    return false;
}

bool CashierService::isExpiredDate(const std::string &expiryDate, const std::string &today)
{
    int expDay = 0, expMonth = 0, expYear = 0;
    int todayDay = 0, todayMonth = 0, todayYear = 0;

    if (!parseDate(expiryDate, expDay, expMonth, expYear))
    {
        return true;
    }

    if (!parseDate(today, todayDay, todayMonth, todayYear))
    {
        return true;
    }

    if (expYear < todayYear)
    {
        return true;
    }
    if (expYear > todayYear)
    {
        return false;
    }

    if (expMonth < todayMonth)
    {
        return true;
    }
    if (expMonth > todayMonth)
    {
        return false;
    }

    return expDay < todayDay;
}

bool CashierService::openDataFile(const std::string &path, std::fstream &file)
{
    ensureFileInitialized(path);
    file.open(path, std::ios::in | std::ios::out | std::ios::binary);
    return file.is_open();
}

void CashierService::ensureFileInitialized(const std::string &path)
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
