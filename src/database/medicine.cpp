#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;


void Medicine:: input() {
    fstream file("medicine.dat", ios::in | ios::out | ios::binary);

      MedicineID= getNextID(file);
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

    void Medicine:: Write(ofstream& out) {
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, Category);
        out.write((char*)&Price, sizeof(Price));
        out.write((char*)&Quantity, sizeof(Quantity));
        writeString(out, ExpiryDate);
        out.put('$');
    }

    void Medicine:: Read(ifstream& in) {
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        Category = readString(in);
        in.read((char*)&Price, sizeof(Price));
        in.read((char*)&Quantity, sizeof(Quantity));
        ExpiryDate = readString(in);
        char delimiter;
in.get(delimiter);
    }

    int Medicine:: recordSize() {
        return sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + Category.size() + sizeof(Price) + sizeof(Quantity) + sizeof(int) + ExpiryDate.size();
    }

    int Medicine::getPrimaryKey() { return MedicineID; }
    string Medicine:: getSecondaryKey() { return MedicineName; }



