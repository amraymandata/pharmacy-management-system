#ifndef MEDICINE_H
#define MEDICINE_H
#include <iostream>
#include <string>
using namespace std;

class Medicine {
    private:
        static int nextID ;
        int medicineID;  // Primary Key
        string medicineName; // Secondary Search Key
        string category;
        double price;
        int quantity;
        string expiryDate;
        int supplierID;
        int reorderLevel;
        int totalSold;
        string batchNumber;
        string dosageForm;
        bool requiresPrescription;
        string status;
    public:

    // Default Constructor
Medicine();


// Parameterized Constructor
Medicine(
int id,
string name,
string cat,
double pr,
int qty,
string exp,
int sup,
int reorder,
int sold,
string batch,
string dosage,
bool prescription,
string stat
);


// Setters

void setMedicineID();
void setMedicineName(string);
void setCategory(string);
void setPrice(double);
void setQuantity(int);
void setExpiryDate(string);
void setSupplierID(int);
void setReorderLevel(int);
void setTotalSold(int);
void setBatchNumber(string);
void setDosageForm(string);
void setRequiresPrescription(bool);
void setStatus(string);
// Getters
int getMedicineID();
string getMedicineName();
string getCategory();
double getPrice();
int getQuantity();
string getExpiryDate();
int getSupplierID();
int getReorderLevel();
int getTotalSold();
string getBatchNumber();
string getDosageForm();
bool getRequiresPrescription();
string getStatus();
// Utilities
void display();

};

#endif