#include <iostream>
#include <fstream>
#include <cstring>
#include "../../include/pharmacy_system.h"
using namespace std;
Medicine::Medicine(){}

// Setters
void Medicine ::setMedicineID(fstream &file){
    string path = "../../data/medicines_nextID.txt";
    medicineID = getNextMedicineID(file) ;
    updateNextMedicineID (medicineID, file);
    
};

void Medicine::setMedicineName(
const char name[]
)
{
    int i;
    for(
       i=0;
       name[i]!='\0'
       && i<sizeof(medicineName)-1;
       i++
    )
    {
        medicineName[i]=name[i];
    }

    medicineName[i]='\0';
}
void Medicine::setCategory(
const char cat[]
)
{
    int i;

    for(
       i=0;
       cat[i]!='\0'
       && i<sizeof(category)-1;
       i++
    )
    {
        category[i]=cat[i];
    }

    category[i]='\0';
}
void Medicine :: setPrice(double p){
    price = p;

} ;
void Medicine :: setQuantity(int QYT){
    quantity = QYT;
} ;
void Medicine::setExpiryDate(
const char exp[]
)
{
    int i;

    for(
       i=0;
       exp[i]!='\0'
       && i<sizeof(expiryDate)-1;
       i++
    )
    {
        expiryDate[i]=exp[i];
    }

    expiryDate[i]='\0';
}
void Medicine :: setSupplierID(int supplierid){
    supplierID = supplierid;
} ;
void Medicine :: setReorderLevel(int reorder){
    reorderLevel =reorder;
} ;
void Medicine :: setTotalSold(int totals){
    totalSold = totals;
} ;
void Medicine::setBatchNumber(
const char batch[]
)
{
    int i;

    for(
       i=0;
       batch[i]!='\0'
       && i<sizeof(batchNumber)-1;
       i++
    )
    {
        batchNumber[i]=batch[i];
    }

    batchNumber[i]='\0';
}
void Medicine::setDosageForm(
const char dose[]
)
{
    int i;

    for(
       i=0;
       dose[i]!='\0'
       && i<sizeof(dosageForm)-1;
       i++
    )
    {
        dosageForm[i]=dose[i];
    }

    dosageForm[i]='\0';
}
void Medicine :: setRequiresPrescription(bool Require){
    requiresPrescription = Require;
} ;
void Medicine::setStatus(
const char st[]
)
{
    int i;

    for(
       i=0;
       st[i]!='\0'
       && i<sizeof(status)-1;
       i++
    )
    {
        status[i]=st[i];
    }

    status[i]='\0';
}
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
         (requiresPrescription ? "Yes" : "No")<<"|"<<
         status<<"|"<<endl;
}
void Medicine::setMedicineData(fstream &file)
{
    setMedicineID(file);
    cout<<"Enter the new medicine:"<<endl;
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
bool Medicine::read(fstream& file)
{
    if(isDeleted(file))
    {
        char mark;
        Header h;

        file.read(&mark,1);

        file.read(
           (char*)&h,
           sizeof(Header)
        );

        return read(file);
    }

    if(!file.read(
       (char*)&medicineID,
       sizeof(medicineID)
    ))
       return false;


    file.getline(medicineName,50,'\0');
    file.getline(category,30,'\0');

    file.read((char*)&price,sizeof(price));
    file.read((char*)&quantity,sizeof(quantity));

    file.getline(expiryDate,20,'\0');

    file.read((char*)&supplierID,sizeof(supplierID));
    file.read((char*)&reorderLevel,sizeof(reorderLevel));
    file.read((char*)&totalSold,sizeof(totalSold));

    file.getline(batchNumber,30,'\0');
    file.getline(dosageForm,20,'\0');

    file.read(
      (char*)&requiresPrescription,
      sizeof(requiresPrescription)
    );

    file.getline(status,20,'\0');

    return true;
}
bool isDeleted(fstream& file)
{
    char mark;

    file.read(&mark,1);
    file.seekg(-1,ios::cur);
    return (mark=='*');
}