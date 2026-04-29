#include <iostream>
#include "../../include/pharmacySystem.h"
#include <fstream>
#include <string>
using namespace std;

void writeString(ofstream &out, const string &str)
{
    int len = (int)str.size();
    out.write((char *)&len, sizeof(len));
    out.write(&str[0], len);
}

string readString(ifstream &in)
{
    int len;
    in.read((char *)&len, sizeof(len));

    char *content = new char[len + 1];
    in.read(content, len);
    content[len] = '\0';

    string str(content);
    delete[] content;
    return str;
}

void Customer ::input()
{

<<<<<<< HEAD
    fstream file("customer.dat", ios::in | ios::out | ios::binary);

    CustomerID = getNextID(file);

    cin.ignore();
    cout << "Enter Customer Name: ";
    getline(cin, CustomerName);
    cout << "Enter Phone: ";
    getline(cin, Phone);
    cout << "Enter Address: ";
    getline(cin, Address);
    cout << "Enter Balance: ";
    cin >> Balance;
}
=======
  cout << "Enter Customer ID: "; cin >> CustomerID;
        cin.ignore();
        cout << "Enter Customer Name: "; getline(cin, CustomerName);
        cout << "Enter Phone: "; getline(cin, Phone);
        cout << "Enter Address: "; getline(cin, Address);
        cout << "Enter Balance: "; cin >> Balance;
    }
>>>>>>> Amr-khaled-OOP

void Customer ::display()
{
    cout << "ID: " << CustomerID << "\nName: " << CustomerName
         << "\nPhone: " << Phone << "\nAddress: " << Address
         << "\nBalance: " << Balance << "\n\n";
}

<<<<<<< HEAD
void Customer ::Write(ofstream &out)
{
    out.write((char *)&CustomerID, sizeof(CustomerID));
    writeString(out, CustomerName);
    writeString(out, Phone);
    writeString(out, Address);
    out.write((char *)&Balance, sizeof(Balance));
    out.put('$');
}
=======
    void Customer :: Write(ofstream& out) {
        out.write((char*)&CustomerID, sizeof(CustomerID));
        writeString(out, CustomerName);
        writeString(out, Phone);
        writeString(out, Address);
        out.write((char*)&Balance, sizeof(Balance));
>>>>>>> Amr-khaled-OOP

void Customer ::Read(ifstream &in)
{
    in.read((char *)&CustomerID, sizeof(CustomerID));
    CustomerName = readString(in);
    Phone = readString(in);
    Address = readString(in);
    in.read((char *)&Balance, sizeof(Balance));

    char delimiter;
    in.get(delimiter);
}

<<<<<<< HEAD
int Customer ::recordSize()
{
    return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
}

int Customer ::getPrimaryKey() { return CustomerID; }
string Customer ::getSecondaryKey() { return CustomerName; }
=======
    }
    

    int Customer :: recordSize() {
        return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
    }

    int Customer :: getPrimaryKey() { return CustomerID; }
    string Customer :: getSecondaryKey() { return CustomerName; }
>>>>>>> Amr-khaled-OOP
