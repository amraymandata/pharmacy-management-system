#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;
void writeString(ostream &out, const string &str)
{
    int len = (int)str.size();
    out.write((char *)&len, sizeof(len));
    if (len > 0)
        out.write(str.data(), len);
}

string readString(istream &in)
{
    int len = 0;
    in.read((char *)&len, sizeof(len));
    if (!in || len < 0)
        return "";

    string str(len, '\0');
    if (len > 0)
        in.read(&str[0], len);
    return str;
}

Customer::Customer()
    : CustomerID(0), Balance(0)
{
}

Customer::Customer(int id, const string& name, const string& phone, const string& address, double balance)
    : CustomerID(id), CustomerName(name), Phone(phone), Address(address), Balance(balance)
{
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

    void Customer :: Write(ostream& out) const {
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
    if (!in) return -1;

    in.seekg(offset);

    int total = 0, len;

    // CustomerID
    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    // CustomerName
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Phone
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Address
    in.read((char*)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    // Balance
    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    return total;
}

int Customer::recordSize() const {
        return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
    }
    int Customer :: getPrimaryKey() const { return CustomerID; }
    string Customer :: getSecondaryKey() const { return CustomerName; }
