#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;

Medicine::Medicine()
    : MedicineID(0), Price(0), Quantity(0)
{
}

Medicine::Medicine(int id, const string& name, const string& category, double price, int quantity, const string& expiryDate)
    : MedicineID(id), MedicineName(name), Category(category), Price(price), Quantity(quantity), ExpiryDate(expiryDate)
{
}

void Medicine:: input() {
     cout << "Enter Medicine ID: "; cin >> MedicineID;
        cin.ignore();
        cout << "Enter Medicine Name: "; getline(cin, MedicineName);
        cout << "Enter Category: "; getline(cin, Category);
        cout << "Enter Price: "; cin >> Price;
        cout << "Enter Quantity: "; cin >> Quantity;
        cin.ignore();
        cout << "Enter Expiry Date: "; getline(cin, ExpiryDate);
    }

    void Medicine:: display() {
        cout << "ID: " << MedicineID << "\nName: " << MedicineName
            << "\nCategory: " << Category << "\nPrice: " << Price
            << "\nQuantity: " << Quantity << "\nExpiry: " << ExpiryDate << "\n\n";
    }

    void Medicine:: Write(ostream& out) const {
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, Category);
        out.write((char*)&Price, sizeof(Price));
        out.write((char*)&Quantity, sizeof(Quantity));
        writeString(out, ExpiryDate);
    }

    void Medicine:: Read(istream& in) {
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        Category = readString(in);
        in.read((char*)&Price, sizeof(Price));
        in.read((char*)&Quantity, sizeof(Quantity));
        ExpiryDate = readString(in);
    
    }



int Medicine::recordSize(const string& fileName, int offset) {
    ifstream in(fileName, ios::binary);
    if (!in) return -1;

    in.seekg(offset);

    int total = 0, len;

    // MedicineID
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // MedicineName
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Category
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Price
    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    // Quantity
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // ExpiryDate
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    return total;
}
  int Medicine::recordSize() const {
        return sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + Category.size() + sizeof(Price) + sizeof(Quantity) + sizeof(int) + ExpiryDate.size();
    }

    int Medicine::getPrimaryKey() const { return MedicineID; }
    string Medicine:: getSecondaryKey() const { return MedicineName; }



