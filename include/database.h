#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <fstream>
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
    void input() ;

    void display() const;

    void Write(ostream& out) const;

    void Read(istream& in) ;

static int recordSize(const string& fileName, int offset);

  int recordSize() const;

void setMedicineID(int id);
int getMedicineID() const;

void setMedicineName(string name);
string getMedicineName() const;

void setCategory(string cat);
string getCategory() const;

void setPrice(double p);
double getPrice() const;

void setQuantity(int q);
int getQuantity() const;

void setExpiryDate(string date);
string getExpiryDate() const;

    int getPrimaryKey() const;

    string getSecondaryKey() const;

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

    void display() const;

    void Write(ostream& out) const;

    void Read(istream& in) ;

static int recordSize(const string& fileName, int offset);   

int recordSize() const;
int getPrimaryKey() const; 
    string getSecondaryKey() const;
    void setCustomerID(int id);
int getCustomerID() const;

void setCustomerName(string name);
string getCustomerName() const;

void setPhone(string phone);
string getPhone() const;

void setAddress(string address);
string getAddress() const;

void setBalance(double b);
double getBalance() const;

};




#endif // DATABASE_H
