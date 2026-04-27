#include <iostream>
#include <fstream>
#include <string>
using namespace std;

 string MED_FILE = "medicine.txt";
 string CUST_FILE = "customer.txt";
 string SALE_FILE = "sales.txt";

void writeString(ofstream& out, const string& str) {
    int len = (int)str.size();
    out.write((char*)&len, sizeof(len));
     out.write(&str[0], len);
}

string readString(ifstream& in) {
    int len;
    in.read((char*)&len, sizeof(len));

    char* content = new char[len + 1];
     in.read(content, len);
    content[len] = '\0';

    string str(content);
    delete[] content;
    return str;
}

class Medicine {
private:
    int MedicineID ;
    string MedicineName;
    string Category;
    double Price ;
    int Quantity ;
    string ExpiryDate;

public:
    void input() {
        cout << "Enter Medicine ID: "; cin >> MedicineID;
        cin.ignore();
        cout << "Enter Medicine Name: "; getline(cin, MedicineName);
        cout << "Enter Category: "; getline(cin, Category);
        cout << "Enter Price: "; cin >> Price;
        cout << "Enter Quantity: "; cin >> Quantity;
        cin.ignore();
        cout << "Enter Expiry Date: "; getline(cin, ExpiryDate);
    }

    void display() {
        cout << "ID: " << MedicineID << "\nName: " << MedicineName
            << "\nCategory: " << Category << "\nPrice: " << Price
            << "\nQuantity: " << Quantity << "\nExpiry: " << ExpiryDate << "\n\n";
    }

    void Write(ofstream& out) {
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, Category);
        out.write((char*)&Price, sizeof(Price));
        out.write((char*)&Quantity, sizeof(Quantity));
        writeString(out, ExpiryDate);
    }

    void Read(ifstream& in) {
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        Category = readString(in);
        in.read((char*)&Price, sizeof(Price));
        in.read((char*)&Quantity, sizeof(Quantity));
        ExpiryDate = readString(in);
    }

    int recordSize() {
        return sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + Category.size() + sizeof(Price) + sizeof(Quantity) + sizeof(int) + ExpiryDate.size();
    }

    int getPrimaryKey() { return MedicineID; }
    string getSecondaryKey() { return MedicineName; }
};

class Customer {
private:
    int CustomerID ;
    string CustomerName;
    string Phone;
    string Address;
    double Balance ;

public:
    void input() {
        cout << "Enter Customer ID: "; cin >> CustomerID;
        cin.ignore();
        cout << "Enter Customer Name: "; getline(cin, CustomerName);
        cout << "Enter Phone: "; getline(cin, Phone);
        cout << "Enter Address: "; getline(cin, Address);
        cout << "Enter Balance: "; cin >> Balance;
    }

    void display() {
        cout << "ID: " << CustomerID << "\nName: " << CustomerName
            << "\nPhone: " << Phone << "\nAddress: " << Address
            << "\nBalance: " << Balance << "\n\n";
    }

    void Write(ofstream& out) {
        out.write((char*)&CustomerID, sizeof(CustomerID));
        writeString(out, CustomerName);
        writeString(out, Phone);
        writeString(out, Address);
        out.write((char*)&Balance, sizeof(Balance));
    }

    void Read(ifstream& in) {
        in.read((char*)&CustomerID, sizeof(CustomerID));
        CustomerName = readString(in);
        Phone = readString(in);
        Address = readString(in);
        in.read((char*)&Balance, sizeof(Balance));
    }

    int recordSize() {
        return sizeof(CustomerID) + sizeof(int) + CustomerName.size() + sizeof(int) + Phone.size() + sizeof(int) + Address.size() + sizeof(Balance);
    }

    int getPrimaryKey() { return CustomerID; }
    string getSecondaryKey() { return CustomerName; }
};

class Sales {
private:
    int SaleID ;
    int MedicineID ;
    string MedicineName;
    string CustomerName;
    int Quantity ;
    double UnitPrice ;
    double TotalPrice ;
    string SaleDate;

public:
    void input() {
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

    void display() {
        cout << "Sale ID: " << SaleID << "\nMedicine ID: " << MedicineID
            << "\nMedicine Name: " << MedicineName
            << "\nCustomer Name: " << CustomerName
            << "\nQuantity: " << Quantity
            << "\nUnit Price: " << UnitPrice
            << "\nTotal Price: " << TotalPrice
            << "\nDate: " << SaleDate << "\n\n";
    }

    void Write(ofstream& out) {
        out.write((char*)&SaleID, sizeof(SaleID));
        out.write((char*)&MedicineID, sizeof(MedicineID));
        writeString(out, MedicineName);
        writeString(out, CustomerName);
        out.write((char*)&Quantity, sizeof(Quantity));
        out.write((char*)&UnitPrice, sizeof(UnitPrice));
        out.write((char*)&TotalPrice, sizeof(TotalPrice));
        writeString(out, SaleDate);
    }

    void Read(ifstream& in) {
        in.read((char*)&SaleID, sizeof(SaleID));
        in.read((char*)&MedicineID, sizeof(MedicineID));
        MedicineName = readString(in);
        CustomerName = readString(in);
        in.read((char*)&Quantity, sizeof(Quantity));
        in.read((char*)&UnitPrice, sizeof(UnitPrice));
        in.read((char*)&TotalPrice, sizeof(TotalPrice));
        SaleDate = readString(in);
    }

    int recordSize() {
        return sizeof(SaleID) + sizeof(MedicineID) + sizeof(int) + MedicineName.size() + sizeof(int) + CustomerName.size() + sizeof(Quantity) + sizeof(UnitPrice) + sizeof(TotalPrice) + sizeof(int) + SaleDate.size();
    }

    int getPrimaryKey() { return SaleID; }
    string getSecondaryKey() { return CustomerName; }
};

int main() {
    cout << "Pharmacy Management  Classes Ready.\n";
    return 0;
}
