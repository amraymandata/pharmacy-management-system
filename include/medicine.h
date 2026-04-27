#ifndef MEDICINE_H
#define MEDICINE_H

#include <iostream>
#include <fstream>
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

void setMedicineID(fstream &file);
void setMedicineName(const char []);
void setCategory(const char []);
void setPrice(double);
void setQuantity(int);
void setExpiryDate(const char []);
void setSupplierID(int);
void setReorderLevel(int);
void setTotalSold(int);
void setBatchNumber(const char []);
void setDosageForm(const char []);
void setRequiresPrescription(bool);
void setStatus(const char []);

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
/*
Displays medicine record data on screen.
Used for printing/search results.
*/
void display()const;
/*
Reads medicine data from user input
(and may generate/set Medicine ID).
*/
void setMedicineData(fstream& file);
/*
Serializes and writes the medicine record
to the binary file.
*/
void write(fstream& file);
/*
Reads one medicine record from the binary file.
Returns false if end of file is reached.
*/
bool read(fstream& file);
/*
Returns the total stored size of the record
used for variable-length storage and First Fit.
*/
int recordSize();
/*
Checks whether the current record is marked
as deleted in the file.
*/
bool isDeleted(fstream& file);
};
#endif