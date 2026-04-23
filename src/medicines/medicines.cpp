#include <iostream>
#include "../../include/medicine.h"
using namespace std;
Medicine::Medicine(){}
Medicine::Medicine(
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
)
{
medicineID=id;
medicineName=name;
category=cat;
price=pr;
quantity=qty;
expiryDate=exp;
supplierID=sup;
reorderLevel=reorder;
totalSold=sold;
batchNumber=batch;
dosageForm=dosage;
requiresPrescription=prescription;
status=stat;
}
// Setters
void Medicine ::setMedicineID(){
    string path = "../../data/medicines_nextID.txt";
    medicineID = getNextMedicineID(path) ;
    updateNextMedicineID (medicineID, path);
    
};

void Medicine :: setMedicineName(string name){
    medicineName = name;
    
};
void Medicine ::  setCategory(string cat){
    category = cat;
};
void Medicine :: setPrice(double p){
    price = p;

} ;
void Medicine :: setQuantity(int QYT){
    quantity = QYT;
} ;
void Medicine :: setExpiryDate(string ExDate){
    expiryDate = ExDate;
} ;
void Medicine :: setSupplierID(int supplierid){
    supplierID = supplierid;
} ;
void Medicine :: setReorderLevel(int reorder){
    reorderLevel =reorder;
} ;
void Medicine :: setTotalSold(int totals){
    totalSold = totals;
} ;
void Medicine :: setBatchNumber(string batch){
    batchNumber = batch;
} ;
void Medicine :: setDosageForm(string Dosageform){
    dosageForm = Dosageform;
} ;
void Medicine :: setRequiresPrescription(bool Require){
    requiresPrescription = Require;
} ;
void Medicine :: setStatus(string st){
    status = st;
} ;

// Getters
int Medicine::getMedicineID()const
{
    return medicineID;
}


string Medicine::getMedicineName()const
{
    return medicineName;
}


string Medicine::getCategory()const
{
    return category;
}


double Medicine::getPrice()const
{
    return price;
}


int Medicine::getQuantity()const
{
    return quantity;
}


string Medicine::getExpiryDate()const
{
    return expiryDate;
}


int Medicine::getSupplierID()const
{
    return supplierID;
}


int Medicine::getReorderLevel()const
{
    return reorderLevel;
}


int Medicine::getTotalSold()const
{
    return totalSold;
}


string Medicine::getBatchNumber()const
{
    return batchNumber;
}


string Medicine::getDosageForm()const
{
    return dosageForm;
}


bool Medicine::getRequiresPrescription()const
{
    return requiresPrescription;
}


string Medicine::getStatus()const
{
    return status;
}
void Medicine::display()const{
    cout<<medicineID<<"|"<<
         medicineName<<"|"<<
         category<<"|"<<
         price<<"|"<<
         quantity<<"|"<<
         expiryDate<<"|"<<
         supplierID<<"|"<<
         reorderLevel<<"|"<<
         totalSold<<"|"<<
         batchNumber<<"|"<<
         dosageForm<<"|"<<
         (requiresPrescription)? "Yes":"No";cout<<"|"<<
         status<<"|"<<endl;
}
void Medicine::setMedicineData(){
    int supplierid;
    cout <<"medicineID"<<": ";
    cin >>medicineID;
    cout <<"medicineName"<<": ";
    cin >>medicineName;
    cout <<"category"<<": ";
    cin>>category;
    cout <<"price"<<": "; 
    cin>>price;
    cout <<"quantity"<<": ";
    cin>>quantity;
    cout <<"expiryDate"<<": ";
    cin>>expiryDate;
    cout <<"supplierID"<<": ";
    cin>>supplierid;
    //check supplierid is exit?
    cout <<"reorderLevel"<<": ";
    cin>>reorderLevel;
    cout <<"totalSold"<<": ";
    cin>>totalSold;
    cout <<"batchNumber"<<": ";
    cin>>batchNumber;
    cout <<"dosageForm"<<": ";
    cin>>dosageForm;
    cout <<"requiresPrescription" <<": ";
    cin>>requiresPrescription;
    cout <<"status"<<": ";
    cin>>status;
    }