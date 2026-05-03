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

static int recordSize(const string& fileName, int offset);

  int recordSize();


    int getPrimaryKey() ;

    string getSecondaryKey() ;

    int getQuantity() { return Quantity; }

    void setQuantity(int q) { Quantity = q; }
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

    void display();

    void Write(ofstream& out) ;

    void Read(ifstream& in) ;

static int recordSize(const string& fileName, int offset);   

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

static int recordSize(const string& fileName, int offset);
    int getPrimaryKey();
    string getSecondaryKey();

    int getMedicineID() { return MedicineID; }
    int getQuantity() { return Quantity; }

    int recordSize();
};


#endif // DATABASE_H