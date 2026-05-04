#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;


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

    void Medicine:: Write(ostream& out) {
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
    if (!in || offset < 0) return -1;

    const int maxStringLength = 10000;

    in.seekg(0, ios::end);
    streampos endPosition = in.tellg();
    if (endPosition == streampos(-1) || static_cast<streamoff>(offset) >= endPosition) return -1;

    in.seekg(offset);
    if (!in) return -1;

    int total = 0, len;

    // MedicineID
    in.seekg(sizeof(int), ios::cur);
    if (!in) return -1;
    total += sizeof(int);

    // MedicineName
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    // Category
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    // Price
    in.seekg(sizeof(double), ios::cur);
    if (!in) return -1;
    total += sizeof(double);

    // Quantity
    in.seekg(sizeof(int), ios::cur);
    if (!in) return -1;
    total += sizeof(int);

    // ExpiryDate
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    return total;
}
  int Medicine::recordSize() {
        return sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + Category.size() + sizeof(Price) + sizeof(Quantity) + sizeof(int) + ExpiryDate.size();
    }

    int Medicine::getPrimaryKey() { return MedicineID; }
    string Medicine:: getSecondaryKey() { return MedicineName; }
    void Medicine::setMedicineID(int id) {
    MedicineID = id;
}

int Medicine::getMedicineID() {
    return MedicineID;
}

void Medicine::setMedicineName(string name) {
    MedicineName = name;
}

string Medicine::getMedicineName() {
    return MedicineName;
}

void Medicine::setCategory(string cat) {
    Category = cat;
}

string Medicine::getCategory() {
    return Category;
}

void Medicine::setPrice(double p) {
    Price = p;
}

double Medicine::getPrice() {
    return Price;
}

void Medicine::setQuantity(int q) {
    Quantity = q;
}

int Medicine::getQuantity() {
    return Quantity;
}

void Medicine::setExpiryDate(string date) {
    ExpiryDate = date;
}

string Medicine::getExpiryDate() {
    return ExpiryDate;
}



