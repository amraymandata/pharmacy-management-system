#include <iostream>
#include <iomanip>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;
#include "../../include/input_validation.h"

void writeString(ostream &out, const string &str)
{
    int len = (int)str.size();
    out.write((char *)&len, sizeof(len));

    if (len > 0)
    {
        out.write(str.data(), len);
    }
}

string readString(istream& in) {
    int len;
    in.read((char*)&len, sizeof(len));

    if (len < 0 || len > 1000000) {
        throw runtime_error("Invalid string length read from file");
    }

    char* content = new char[len + 1];
    in.read(content, len);
    content[len] = '\0';

    string str(content);
    delete[] content;
    return str;
}

void Customer::input()
{
    cout << "  Enter Customer ID: ";
    // FIXED: replaced unsafe cin with validated input
    CustomerID = getValidInt("  Enter Customer ID: ");
    cin.ignore();
    cout << "  Enter Customer Name: ";
    getline(cin, CustomerName);
    cout << "  Enter Phone: ";
    getline(cin, Phone);
    cout << "  Enter Address: ";
    getline(cin, Address);
    cout << "  Enter Balance: ";
    // FIXED: replaced unsafe cin with validated input
    Balance = getValidFloat("  Enter Balance: ");
}

void Customer::display() const
{
    cout << "  " << left << setw(14) << "ID:" << CustomerID << "\n";
    cout << "  " << left << setw(14) << "Name:" << CustomerName << "\n";
    cout << "  " << left << setw(14) << "Phone:" << Phone << "\n";
    cout << "  " << left << setw(14) << "Address:" << Address << "\n";
    cout << "  " << left << setw(14) << "Balance:" << fixed << setprecision(2) << Balance << "\n";
    cout << "\n";
}

void Customer::Write(ostream &out) const
{
    out.write((char *)&CustomerID, sizeof(CustomerID));
    writeString(out, CustomerName);
    writeString(out, Phone);
    writeString(out, Address);
    out.write((char *)&Balance, sizeof(Balance));
}

void Customer::Read(istream &in)
{
    in.read((char *)&CustomerID, sizeof(CustomerID));
    CustomerName = readString(in);
    Phone = readString(in);
    Address = readString(in);
    in.read((char *)&Balance, sizeof(Balance));
}

int Customer::recordSize(const string &fileName, int offset)
{
    ifstream in(fileName, ios::binary);

    in.seekg(offset);

    int total = 0, len;

    in.seekg(sizeof(int), ios::cur);
    total += sizeof(int);

    in.read((char *)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    in.read((char *)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    in.read((char *)&len, sizeof(int));
    in.seekg(len, ios::cur);
    total += sizeof(int) + len;

    in.seekg(sizeof(double), ios::cur);
    total += sizeof(double);

    return total;
}

int Customer::recordSize() const
{
    return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
}

int Customer::getPrimaryKey() const { return CustomerID; }
string Customer::getSecondaryKey() const { return CustomerName; }

void Customer::setCustomerID(int id)
{
    CustomerID = id;
}

int Customer::getCustomerID() const
{
    return CustomerID;
}

void Customer::setCustomerName(string name)
{
    CustomerName = name;
}

string Customer::getCustomerName() const
{
    return CustomerName;
}

void Customer::setPhone(string phone)
{
    Phone = phone;
}

string Customer::getPhone() const
{
    return Phone;
}

void Customer::setAddress(string address)
{
    Address = address;
}

string Customer::getAddress() const
{
    return Address;
}

void Customer::setBalance(double b)
{
    Balance = b;
}

double Customer::getBalance() const
{
    return Balance;
}
