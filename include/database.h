#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;



void writeString(ofstream& out, const string& str) ;

string readString(ifstream& in);



class Medicine {
private:
    int MedicineID ;
    string MedicineName;
    string Category;
    double Price ;
    int Quantity ;
    string ExpiryDate;

public:
    void input() ;

    void display() ;

    void Write(ofstream& out) ;

    void Read(ifstream& in) ;

    int recordSize() ;
    int getPrimaryKey() ;
    string getSecondaryKey() ;
};

class Customer {
private:
    int CustomerID ;
    string CustomerName;
    string Phone;
    string Address;
    double Balance ;

public:
    void input() ;

    void display() {
        cout << "ID: " << CustomerID << "\nName: " << CustomerName
            << "\nPhone: " << Phone << "\nAddress: " << Address
            << "\nBalance: " << Balance << "\n\n";
    }

    void Write(ofstream& out) ;

    void Read(ifstream& in) ;

    int recordSize();
    int getPrimaryKey(); 
    string getSecondaryKey() ;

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
    void input() ;
    void display();
    void Write(ofstream& out);

    void Read(ifstream& in) ;

    int recordSize() ;

    int getPrimaryKey();
    string getSecondaryKey();
};


#endif // DATABASE_H