#include <iostream>
#include <iomanip>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;
#include "../../include/input_validation.h"


void Medicine::input() {
    // FIXED: replaced unsafe cin with validated input
    MedicineID = getValidInt("  Enter Medicine ID: ");
    // preserve original behavior: caller used cin.ignore() after >>, so keep it
    cin.ignore();
    cout << "  Enter Medicine Name: "; getline(cin, MedicineName);
    cout << "  Enter Category: "; getline(cin, Category);
    // FIXED: replaced unsafe cin with validated input
    Price = getValidFloat("  Enter Price: ");
    // FIXED: replaced unsafe cin with validated input
    Quantity = getValidInt("  Enter Quantity: ");
    cin.ignore();
    cout << "  Enter Expiry Date: "; getline(cin, ExpiryDate);
}

void Medicine::display() const {
    cout << "  " << left << setw(14) << "ID:" << MedicineID << "\n";
    cout << "  " << left << setw(14) << "Name:" << MedicineName << "\n";
    cout << "  " << left << setw(14) << "Category:" << Category << "\n";
    cout << "  " << left << setw(14) << "Price:" << fixed << setprecision(2) << Price << "\n";
    cout << "  " << left << setw(14) << "Quantity:" << Quantity << "\n";
    cout << "  " << left << setw(14) << "Expiry:" << ExpiryDate << "\n";
    cout << "\n";
}

void Medicine::Write(ostream& out) const {
    out.write((char*)&MedicineID, sizeof(MedicineID));
    writeString(out, MedicineName);
    writeString(out, Category);
    out.write((char*)&Price, sizeof(Price));
    out.write((char*)&Quantity, sizeof(Quantity));
    writeString(out, ExpiryDate);
}

void Medicine::Read(istream& in) {
    in.read((char*)&MedicineID, sizeof(MedicineID));
    MedicineName = readString(in);
    Category = readString(in);
    in.read((char*)&Price, sizeof(Price));
    in.read((char*)&Quantity, sizeof(Quantity));
    ExpiryDate = readString(in);
}

int Medicine::recordSize(const string& fileName, int offset) {
    ifstream in(fileName, ios::binary);

    in.seekg(offset);

    int total = 0, len;

    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    return total;
}

int Medicine::recordSize() const {
    return sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + Category.size() + sizeof(Price) + sizeof(Quantity) + sizeof(int) + ExpiryDate.size();
}

int Medicine::getPrimaryKey() const { return MedicineID; }
string Medicine::getSecondaryKey() const { return MedicineName; }

void Medicine::setMedicineID(int id) {
    MedicineID = id;
}

int Medicine::getMedicineID() const {
    return MedicineID;
}

void Medicine::setMedicineName(string name) {
    MedicineName = name;
}

string Medicine::getMedicineName() const {
    return MedicineName;
}

void Medicine::setCategory(string cat) {
    Category = cat;
}

string Medicine::getCategory() const {
    return Category;
}

void Medicine::setPrice(double p) {
    Price = p;
}

double Medicine::getPrice() const {
    return Price;
}

void Medicine::setQuantity(int q) {
    Quantity = q;
}

int Medicine::getQuantity() const {
    return Quantity;
}

void Medicine::setExpiryDate(string date) {
    ExpiryDate = date;
}

string Medicine::getExpiryDate() const {
    return ExpiryDate;
}
