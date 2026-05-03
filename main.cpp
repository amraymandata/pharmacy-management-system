#include "include/pharmacySystem.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

static void createDataFile(const string& fileName)
{
    filesystem::create_directories("data");
    fstream file(fileName, ios::binary | ios::out | ios::trunc);
    int header = -1;
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
}

template <class T>
static T readRecordAt(fstream& file, int offset)
{
    T record;
    file.clear();
    file.seekg(offset, ios::beg);
    record.Read(file);
    return record;
}

template <class T>
static void printRecordByID(FileManager<T>& manager, fstream& file, int id)
{
    int offset = -1;
    if (!manager.searchByID(id, offset))
    {
        cout << "ID " << id << " not found\n";
        return;
    }

    T record = readRecordAt<T>(file, offset);
    record.display();
}

static void resetIndexes()
{
    medicinePrimaryIndex.clear();
    medicineSecondaryIndex.clear();
    customerPrimaryIndex.clear();
    customerSecondaryIndex.clear();
    salesPrimaryIndex.clear();
    salesSecondaryIndex.clear();
}

static void testMedicine()
{
    cout << "\n--- Medicine tests ---\n";
    const string fileName = "data/Medicine.dat";
    createDataFile(fileName);

    fstream file(fileName, ios::binary | ios::in | ios::out);
    FileManager<Medicine> manager;

    manager.insertRecord(Medicine(101, "Panadol", "Painkiller", 25.5, 100, "2027-01-01"), file);
    manager.insertRecord(Medicine(102, "Augmentin", "Antibiotic", 145, 40, "2026-12-01"), file);
    manager.insertRecord(Medicine(103, "Cataflam", "Painkiller", 60, 70, "2027-08-15"), file);

    cout << "Search by ID 102:\n";
    printRecordByID(manager, file, 102);

    int ids[10] = {-1};
    if (manager.searchByName("Panadol", ids))
        cout << "Search by name Panadol -> first ID: " << ids[0] << "\n";

    manager.updateByID(102, Medicine(102, "Augmentin", "Antibiotic", 150, 35, "2027-02-01"), file);
    cout << "After update ID 102:\n";
    printRecordByID(manager, file, 102);

    manager.deleteByID(103, file);
    cout << "After delete ID 103, found? " << (manager.searchByID(103, ids[0]) ? "yes" : "no") << "\n";
}

static void testCustomer()
{
    cout << "\n--- Customer tests ---\n";
    const string fileName = "data/Customer.dat";
    createDataFile(fileName);

    fstream file(fileName, ios::binary | ios::in | ios::out);
    FileManager<Customer> manager;

    manager.insertRecord(Customer(201, "Ahmed Ali", "01000000001", "Cairo", 250), file);
    manager.insertRecord(Customer(202, "Mona Samir", "01000000002", "Giza", 100), file);
    manager.insertRecord(Customer(203, "Ahmed Ali", "01000000003", "Alex", 300), file);

    cout << "Search by ID 201:\n";
    printRecordByID(manager, file, 201);

    int ids[10] = {-1};
    if (manager.searchByName("Ahmed Ali", ids))
        cout << "Search by name Ahmed Ali -> IDs: " << ids[0] << ", " << ids[1] << "\n";

    manager.updateByID(202, Customer(202, "Mona Samir", "01000000002", "Giza", 175), file);
    cout << "After update ID 202:\n";
    printRecordByID(manager, file, 202);

    manager.deleteByID(203, file);
    cout << "After delete ID 203, found? " << (manager.searchByID(203, ids[0]) ? "yes" : "no") << "\n";
}

static void testSales()
{
    cout << "\n--- Sales tests ---\n";
    const string fileName = "data/Sales.dat";
    createDataFile(fileName);

    fstream file(fileName, ios::binary | ios::in | ios::out);
    FileManager<Sales> manager;

    manager.insertRecord(Sales(301, 101, "Panadol", "Ahmed Ali", 2, 25.5, "2026-05-03"), file);
    manager.insertRecord(Sales(302, 102, "Augmentin", "Mona Samir", 1, 145, "2026-05-03"), file);
    manager.insertRecord(Sales(303, 101, "Panadol", "Ahmed Ali", 3, 25.5, "2026-05-04"), file);

    cout << "Search by ID 302:\n";
    printRecordByID(manager, file, 302);

    int ids[10] = {-1};
    if (manager.searchByName("Ahmed Ali", ids))
        cout << "Search by customer name Ahmed Ali -> IDs: " << ids[0] << ", " << ids[1] << "\n";

    manager.updateByID(302, Sales(302, 102, "Augmentin", "Mona Samir", 2, 150, "2026-05-05"), file);
    cout << "After update ID 302:\n";
    printRecordByID(manager, file, 302);

    manager.deleteByID(303, file);
    cout << "After delete ID 303, found? " << (manager.searchByID(303, ids[0]) ? "yes" : "no") << "\n";
}

int main()
{
    resetIndexes();
    testMedicine();
    testCustomer();
    testSales();

    saveAllIndexes();
    resetIndexes();
    loadAllIndexes();
    cout << "Index reload check, medicine ID 101 offset: " << GetOffset(101, FileType::Medicine) << "\n";

    cout << "\nAll smoke tests finished.\n";
    return 0;
}
