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

void setMedicineID(int id);
int getMedicineID();

void setMedicineName(string name);
string getMedicineName();

void setCategory(string cat);
string getCategory();

void setPrice(double p);
double getPrice();

void setQuantity(int q);
int getQuantity();

void setExpiryDate(string date);
string getExpiryDate();

    int getPrimaryKey() ;

    string getSecondaryKey() ;

    // FIXED: removed duplicate inline getQuantity() and setQuantity() - already declared above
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
    void setCustomerID(int id);
int getCustomerID();

void setCustomerName(string name);
string getCustomerName();

void setPhone(string phone);
string getPhone();

void setAddress(string address);
string getAddress();

void setBalance(double b);
double getBalance();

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

    // FIXED: removed duplicate inline getMedicineID() and getQuantity() - already declared below

    int recordSize();
void setSaleID(int id);
int getSaleID();

void setMedicineID(int id);
int getMedicineID();

void setMedicineName(string name);
string getMedicineName();

void setCustomerName(string name);
string getCustomerName();

void setQuantity(int q);
int getQuantity();

void setUnitPrice(double p);
double getUnitPrice();

void setTotalPrice(double p);
double getTotalPrice();

void setSaleDate(string date);
string getSaleDate();



    
};


#endif // DATABASE_H