#include <iostream>
#include <fstream>
#include <cstring>
#include "../../include/medicine.h"
using namespace std;
Medicine::Medicine(){}

// Setters
void Medicine ::setMedicineID(){
    string path = "../../data/medicines_nextID.txt";
    medicineID = getNextMedicineID(path) ;
    updateNextMedicineID (medicineID, path);
    
};

// void Medicine :: setMedicineName(string name){
//     medicineName = name;
    
// };
// void Medicine ::  setCategory(string cat){
//     category = cat;
// };
// void Medicine :: setPrice(double p){
//     price = p;

// } ;
// void Medicine :: setQuantity(int QYT){
//     quantity = QYT;
// } ;
// void Medicine :: setExpiryDate(string ExDate){
//     expiryDate = ExDate;
// } ;
// void Medicine :: setSupplierID(int supplierid){
//     supplierID = supplierid;
// } ;
// void Medicine :: setReorderLevel(int reorder){
//     reorderLevel =reorder;
// } ;
// void Medicine :: setTotalSold(int totals){
//     totalSold = totals;
// } ;
// void Medicine :: setBatchNumber(string batch){
//     batchNumber = batch;
// } ;
// void Medicine :: setDosageForm(string Dosageform){
//     dosageForm = Dosageform;
// } ;
// void Medicine :: setRequiresPrescription(bool Require){
//     requiresPrescription = Require;
// } ;
// void Medicine :: setStatus(string st){
//     status = st;
// } ;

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
void Medicine::setMedicineData(fstream file)
{
    medicineID =getNextMedicineID(file);
    cin.ignore();

    cout<<"medicineName: ";
    cin.getline(medicineName,50);

    cout<<"category: ";
    cin.getline(category,30);

    cout<<"price: ";
    cin>>price;

    cout<<"quantity: ";
    cin>>quantity;

    cin.ignore();

    cout<<"expiryDate: ";
    cin.getline(expiryDate,20);

    cout<<"supplierID: ";
    cin>>supplierID;

    cout<<"reorderLevel: ";
    cin>>reorderLevel;

    cout<<"totalSold: ";
    cin>>totalSold;

    cin.ignore();

    cout<<"batchNumber: ";
    cin.getline(batchNumber,30);

    cout<<"dosageForm: ";
    cin.getline(dosageForm,20);

    cout<<"requiresPrescription (0/1): ";
    cin>>requiresPrescription;

    cin.ignore();

    cout<<"status: ";
    cin.getline(status,20);
}
int Medicine::recordSize()
{
   return
   sizeof(medicineID)
 + strlen(medicineName)+1
 + strlen(category)+1

 + sizeof(price)
 + sizeof(quantity)

 + strlen(expiryDate)+1

 + sizeof(supplierID)
 + sizeof(reorderLevel)
 + sizeof(totalSold)

 + strlen(batchNumber)+1
 + strlen(dosageForm)+1

 + sizeof(requiresPrescription)

 + strlen(status)+1;
}

void Medicine::write(fstream& file)
{
    // Primary key
    file.write((char*)&medicineID,sizeof(medicineID));

    // variable strings
    file.write(medicineName,strlen(medicineName)+1);
    file.write(category,strlen(category)+1);

    // numeric fields
    file.write((char*)&price,sizeof(price));
    file.write((char*)&quantity,sizeof(quantity));

    file.write(expiryDate,strlen(expiryDate)+1);

    file.write((char*)&supplierID,sizeof(supplierID));
    file.write((char*)&reorderLevel,sizeof(reorderLevel));
    file.write((char*)&totalSold,sizeof(totalSold));

    file.write(batchNumber,strlen(batchNumber)+1);
    file.write(dosageForm,strlen(dosageForm)+1);

    file.write(
      (char*)&requiresPrescription,
      sizeof(requiresPrescription)
    );

    file.write(status,strlen(status)+1);
}