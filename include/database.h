#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <fstream>
#include <istream>
#include <ostream>
#include <string>
using namespace std;



void writeString(ostream& out, const string& str) ;

string readString(istream& in);

class Medicine {
private:
    int MedicineID ;
    string MedicineName;
    string Category;
    double Price ;
    int Quantity ;
    string ExpiryDate;

public:
    Medicine();
    Medicine(int id, const string& name, const string& category, double price, int quantity, const string& expiryDate);

    void input() ;

    void display() ;

    void Write(ostream& out) const ;

    void Read(istream& in) ;

static int recordSize(const string& fileName, int offset);

  int recordSize() const;


    int getPrimaryKey() const;

    string getSecondaryKey() const;
};

class Customer {
private:
    int CustomerID ;
    string CustomerName;
    string Phone;
    string Address;
    double Balance ;

public:
    Customer();
    Customer(int id, const string& name, const string& phone, const string& address, double balance);

    void input() ;

    void display();

    void Write(ostream& out) const ;

    void Read(istream& in) ;

static int recordSize(const string& fileName, int offset);   

int recordSize() const;
int getPrimaryKey() const; 
    string getSecondaryKey() const;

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
    Sales();
    Sales(int saleID, int medicineID, const string& medicineName, const string& customerName, int quantity, double unitPrice, const string& saleDate);

    void input() ;
    void display();
    void Write(ostream& out) const;

    void Read(istream& in) ;

static int recordSize(const string& fileName, int offset);
    int getPrimaryKey() const;
    string getSecondaryKey() const;

    int recordSize() const;
};


#endif // DATABASE_H
