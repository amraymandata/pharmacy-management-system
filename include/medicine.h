#ifndef MEDICINE_H
#define MEDICINE_H
#include "id_generator.h"
#include "file_header.h"
#include "add_medicine.h"
#include "avail_operations.h"
#include <iostream>
#include <string>
using namespace std;

class Medicine {
    private:
    int medicineID;

    char medicineName[50];
    char category[30];
    double price;
    int quantity;

    char expiryDate[15];
    int supplierID;
    int reorderLevel;
    int totalSold;

    char batchNumber[30];
    char dosageForm[20];

    bool requiresPrescription;

    char status[20];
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
int getMedicineID()const;
string getMedicineName()const;
string getCategory()const;
double getPrice()const;
int getQuantity()const;
string getExpiryDate()const;
int getSupplierID()const;
int getReorderLevel()const;
int getTotalSold()const;
string getBatchNumber()const;
string getDosageForm()const;
bool getRequiresPrescription()const;
string getStatus()const;
// Utilities
void display()const;
void setMedicineData(fstream file);
void write(fstream& file);
int recordSize();
};
#endif