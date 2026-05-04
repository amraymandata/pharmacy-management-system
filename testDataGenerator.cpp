#include "include/pharmacySystem.h"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

void copyNameToArray(const string& name, char nameArr[50]) {
    strncpy(nameArr, name.c_str(), 49);
    nameArr[49] = '\0';
}

int main() {
    loadAllIndexes();

    fstream medFile("data/medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("data/customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("data/sales.dat", ios::in | ios::out | ios::binary);

    // Create files if they don't exist
    int header = -1;
    if (!medFile) {
        medFile.clear();
        medFile.open("data/medicine.dat", ios::out | ios::binary);
        medFile.write((char*)&header, sizeof(int));
        medFile.close();
        medFile.open("data/medicine.dat", ios::in | ios::out | ios::binary);
    }
    if (!custFile) {
        custFile.clear();
        custFile.open("data/customer.dat", ios::out | ios::binary);
        custFile.write((char*)&header, sizeof(int));
        custFile.close();
        custFile.open("data/customer.dat", ios::in | ios::out | ios::binary);
    }
    if (!salesFile) {
        salesFile.clear();
        salesFile.open("data/sales.dat", ios::out | ios::binary);
        salesFile.write((char*)&header, sizeof(int));
        salesFile.close();
        salesFile.open("data/sales.dat", ios::in | ios::out | ios::binary);
    }

    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    // Add 20 medicines with non-sorted IDs
    int medIDs[] = {15, 3, 18, 7, 12, 2, 19, 5, 14, 1, 20, 4, 17, 8, 11, 6, 16, 9, 13, 10};
    string medNames[] = {"Aspirin", "Paracetamol", "Ibuprofen", "Amoxicillin", "Penicillin",
                        "Cetirizine", "Loratadine", "Omeprazole", "Metformin", "Lisinopril",
                        "Atorvastatin", "Simvastatin", "Amlodipine", "Enalapril", "Furosemide",
                        "Spironolactone", "Warfarin", "Clopidogrel", "Acetaminophen", "Diclofenac"};

    for (int i = 0; i < 20; i++) {
        Medicine med;
        med.setMedicineID(medIDs[i]);
        med.setMedicineName(medNames[i]);
        med.setCategory("General");
        med.setPrice(100 + (i * 10));
        med.setQuantity(50 + i);
        med.setExpiryDate("2025-12-31");
        FMed.insertRecord(med, medFile, 'M');
    }
    cout << "Added 20 medicines\n";

    // Add 20 customers with non-sorted IDs
    int custIDs[] = {25, 5, 28, 9, 22, 2, 29, 7, 24, 1, 30, 4, 27, 8, 21, 6, 26, 10, 23, 3};
    string custNames[] = {"Ahmed", "Faris", "Sara", "Noor", "Omar",
                        "Layla", "Zain", "Raya", "Hassan", "Mona",
                        "Karim", "Hana", "Amina", "Youssef", "Dina",
                        "Tariq", "Leila", "Samir", "Rana", "Khalid"};

    for (int i = 0; i < 20; i++) {
        Customer cust;
        cust.setCustomerID(custIDs[i]);
        cust.setCustomerName(custNames[i]);
        cust.setPhone("010123456" + to_string(i));
        cust.setAddress("Cairo, Egypt");
        cust.setBalance(1000 + (i * 100));
        FCust.insertRecord(cust, custFile, 'C');
    }
    cout << "Added 20 customers\n";

    // Add 20 sales with non-sorted IDs
    int saleIDs[] = {35, 8, 38, 12, 32, 3, 39, 6, 34, 1, 40, 5, 37, 10, 31, 7, 36, 11, 33, 2};

    for (int i = 0; i < 20; i++) {
        Sales sale;
        sale.setSaleID(saleIDs[i]);
        sale.setMedicineID(medIDs[i]);
        sale.setMedicineName(medNames[i]);
        sale.setCustomerName(custNames[i]);
        sale.setQuantity(5 + i);
        sale.setUnitPrice(100 + (i * 10));
        sale.setTotalPrice((5 + i) * (100 + (i * 10)));
        sale.setSaleDate("2026-05-04");
        FSales.insertRecord(sale, salesFile, 'S');
    }
    cout << "Added 20 sales\n";

    medFile.close();
    custFile.close();
    salesFile.close();

    saveAllIndexes();
    cout << "All test data added and saved!\n";
    return 0;
}
