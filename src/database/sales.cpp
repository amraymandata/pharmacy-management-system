#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;

Sales::Sales()
    : SaleID(0), MedicineID(0), Quantity(0), UnitPrice(0), TotalPrice(0)
{
}

Sales::Sales(int saleID, int medicineID, const string& medicineName, const string& customerName, int quantity, double unitPrice, const string& saleDate)
    : SaleID(saleID),
      MedicineID(medicineID),
      MedicineName(medicineName),
      CustomerName(customerName),
      Quantity(quantity),
      UnitPrice(unitPrice),
      TotalPrice(quantity * unitPrice),
      SaleDate(saleDate)
{
}

    void Sales :: input() {
         cout << "Enter Sale ID: "; cin >> SaleID;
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
    

    void Sales :: Write(ostream& out) const {
        out.write((char*)&SaleID, sizeof(SaleID));
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, CustomerName);
        out.write((char*)&Quantity, sizeof(Quantity));
        out.write((char*)&UnitPrice, sizeof(UnitPrice));
        out.write((char*)&TotalPrice, sizeof(TotalPrice));
        writeString(out, SaleDate);
    }

    void Sales :: Read(istream& in) {
        in.read((char*)&SaleID, sizeof(SaleID));
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        CustomerName = readString(in);
        in.read((char*)&Quantity, sizeof(Quantity));
        in.read((char*)&UnitPrice, sizeof(UnitPrice));
        in.read((char*)&TotalPrice, sizeof(TotalPrice));
        SaleDate = readString(in);

    }


int Sales::recordSize(const string& fileName, int offset) {
    ifstream in(fileName, ios::binary);
    if (!in) return -1;

    in.seekg(offset);

    int total = 0, len;

    // SaleID
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // MedicineID
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // MedicineName
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // CustomerName
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Quantity
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // UnitPrice
    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    // TotalPrice
    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    // SaleDate
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    return total;
}
 int Sales::recordSize() const {
        return sizeof(SaleID) + sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + CustomerName.size() + sizeof(Quantity) + sizeof(UnitPrice) + sizeof(TotalPrice) + sizeof(int) + SaleDate.size();
    }
    int  Sales ::getPrimaryKey() const { return SaleID; }
    string  Sales :: getSecondaryKey() const { return CustomerName; }

