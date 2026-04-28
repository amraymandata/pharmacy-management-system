#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;


    void Sales :: input() {
        fstream file("sales.dat", ios::in | ios::out | ios::binary);
        SaleID = getNextID(file);
        cout << "Enter Medicine ID: "; cin >> MedicineID;
        cin.ignore();
        cout << "Enter Medicine Name: "; getline(cin, MedicineName);
        cout << "Enter Customer Name: "; getline(cin, CustomerName);
        cout << "Enter Quantity: "; cin >> Quantity;
        cout << "Enter Unit Price: "; cin >> UnitPrice;
        TotalPrice = Quantity * UnitPrice;
        cin.ignore();
        cout << "Enter Sale Date: "; getline(cin, SaleDate);
    }

    void Sales :: display() {
        cout << "Sale ID: " << SaleID << "\nMedicine ID: " << MedicineID
            << "\nMedicine Name: " << MedicineName
            << "\nCustomer Name: " << CustomerName
            << "\nQuantity: " << Quantity
            << "\nUnit Price: " << UnitPrice
            << "\nTotal Price: " << TotalPrice
            << "\nDate: " << SaleDate << "\n\n";
    }

    void Sales :: Write(ofstream& out) {
        out.write((char*)&SaleID, sizeof(SaleID));
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, CustomerName);
        out.write((char*)&Quantity, sizeof(Quantity));
        out.write((char*)&UnitPrice, sizeof(UnitPrice));
        out.write((char*)&TotalPrice, sizeof(TotalPrice));
        writeString(out, SaleDate);
        out.put('$');
    }

    void Sales :: Read(ifstream& in) {
        in.read((char*)&SaleID, sizeof(SaleID));
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        CustomerName = readString(in);
        in.read((char*)&Quantity, sizeof(Quantity));
        in.read((char*)&UnitPrice, sizeof(UnitPrice));
        in.read((char*)&TotalPrice, sizeof(TotalPrice));
        SaleDate = readString(in);
                char delimiter;
in.get(delimiter);


    }

    int  Sales ::recordSize() {
        return sizeof(SaleID) + sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + CustomerName.size() + sizeof(Quantity) + sizeof(UnitPrice) + sizeof(TotalPrice) + sizeof(int) + SaleDate.size();
    }

    int  Sales ::getPrimaryKey() { return SaleID; }
    string  Sales :: getSecondaryKey() { return CustomerName; }

