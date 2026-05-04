#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;
void writeString(ostream &out, const string &str)
{
    int len = (int)str.size();
    out.write((char *)&len, sizeof(len));

    if (len > 0) {
        out.write(str.data(), len);
    }
}

string readString(istream &in)
{
    const int maxStringLength = 10000;
    int len = 0;

    if (!in.read((char *)&len, sizeof(len))) {
        in.setstate(ios::failbit);
        return "";
    }

    // FIX: validate string length to prevent bad_alloc
    if (len < 0 || len > maxStringLength) {
        in.setstate(ios::failbit);
        return "";
    }

    streampos currentPosition = in.tellg();
    if (currentPosition == streampos(-1)) {
        in.setstate(ios::failbit);
        return "";
    }

    in.seekg(0, ios::end);
    streampos endPosition = in.tellg();
    if (endPosition == streampos(-1)) {
        in.setstate(ios::failbit);
        return "";
    }

    if (static_cast<streamoff>(len) > endPosition - currentPosition) {
        in.setstate(ios::failbit);
        return "";
    }

    in.seekg(currentPosition);

    string str(len, '\0');

    if (len > 0 && !in.read(&str[0], len)) {
        in.setstate(ios::failbit);
        return "";
    }

    return str;
}

void Customer ::input()
{

      cout << "Enter Customer ID: "; cin >> CustomerID;
        cin.ignore();
        cout << "Enter Customer Name: "; getline(cin, CustomerName);
        cout << "Enter Phone: "; getline(cin, Phone);
        cout << "Enter Address: "; getline(cin, Address);
        cout << "Enter Balance: "; cin >> Balance;
}

void Customer ::display()
{
    cout << "ID: " << CustomerID << "\nName: " << CustomerName
         << "\nPhone: " << Phone << "\nAddress: " << Address
         << "\nBalance: " << Balance << "\n\n";
}

    void Customer :: Write(ostream& out) {
        out.write((char*)&CustomerID, sizeof(CustomerID));
        writeString(out, CustomerName);
        writeString(out, Phone);
        writeString(out, Address);
        out.write((char*)&Balance, sizeof(Balance));
    }
    
void Customer ::Read(istream &in)
{
  in.read((char*)&CustomerID, sizeof(CustomerID));
        CustomerName = readString(in);
        Phone = readString(in);
        Address = readString(in);
        in.read((char*)&Balance, sizeof(Balance));
}


int Customer::recordSize(const string& fileName, int offset) {
    ifstream in(fileName, ios::binary);
    if (!in || offset < 0) return -1;

    const int maxStringLength = 10000;

    in.seekg(0, ios::end);
    streampos endPosition = in.tellg();
    if (endPosition == streampos(-1) || static_cast<streamoff>(offset) >= endPosition) return -1;

    in.seekg(offset);
    if (!in) return -1;

    int total = 0, len;

    // CustomerID
    in.seekg(sizeof(int), ios::cur);
    if (!in) return -1;
    total += sizeof(int);

    // CustomerName
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    // Phone
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    // Address
    if (!in.read((char*)&len, sizeof(int)) || len < 0 || len > maxStringLength) return -1;
    if (in.tellg() == streampos(-1) || static_cast<streamoff>(len) > endPosition - in.tellg()) return -1;
    in.seekg(len, ios::cur);
    if (!in) return -1;
    total += sizeof(int) + len;

    // Balance
    in.seekg(sizeof(double), ios::cur);
    if (!in) return -1;
    total += sizeof(double);

    return total;
}

int Customer::recordSize() {
        return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
    }
    int Customer :: getPrimaryKey() { return CustomerID; }
    string Customer :: getSecondaryKey() { return CustomerName; }
    void Customer::setCustomerID(int id) {
    CustomerID = id;
}

int Customer::getCustomerID() {
    return CustomerID;
}

void Customer::setCustomerName(string name) {
    CustomerName = name;
}

string Customer::getCustomerName() {
    return CustomerName;
}

void Customer::setPhone(string phone) {
    Phone = phone;
}

string Customer::getPhone() {
    return Phone;
}

void Customer::setAddress(string address) {
    Address = address;
}

string Customer::getAddress() {
    return Address;
}

void Customer::setBalance(double b) {
    Balance = b;
}

double Customer::getBalance() {
    return Balance;
}
