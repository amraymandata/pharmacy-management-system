#include "include/pharmacySystem.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cstring> // FIXED: added for strncpy

using namespace std;

// typedef map<int, int> PrimaryMap; 
// typedef multimap<string, int> SecondaryMap;


// template <typename T>
// void loadData(fstream& file, PrimaryMap& primary, SecondaryMap& secondary) {
//     if (!file.is_open()) return;
//     primary.clear();
//     secondary.clear();
//     file.clear();
//     file.seekg(sizeof(int), ios::beg); 

//     while (true) {
//         int offset = file.tellg();
//         char mark;
//         if (!file.read(&mark, 1)) break; 

//         int nextFree, bodySize;
//         file.read((char*)&nextFree, sizeof(int));
//         file.read((char*)&bodySize, sizeof(int));

//         if (mark == 'A') { 
//             T record;
//             record.Read((ifstream&)file); 
//             primary[record.getPrimaryKey()] = offset;
//             secondary.insert({record.getSecondaryKey(), record.getPrimaryKey()});
//         } else {
//             file.seekg(bodySize, ios::cur); 
//         }
//     }
// }


template <typename T>
void entityMenu(fstream& file, char fileChar, string title, FileManager<T>& fm) {
    int choice;
    do {
        cout << "\n--- " << title << " Management ---\n";
        cout << "1. Add | 2. Search (ID) | 3. Search (Name) | 4. Delete | 5. Display All | 6. Display Top 5 | 0. Back\n";
        cout << "Choice: "; cin >> choice;

        if (choice == 1) { 
            T record; record.input();
            fm.insertRecord(record, file, fileChar); //
            cout << "Record Added.\n";
        } 
        else if (choice == 2) { 
            bool condition = false;
        do{ 
            int id; cout << "Enter ID: "; cin >> id;
            int offset; // FIXED: declared offset here
          if(fm.searchByID(id, offset, fileChar)) { // FIXED: searchByID -> fm.searchByID
                file.clear();
                file.seekg(offset , ios::beg);
                T record; record.Read((ifstream&)file); 
                record.display();
                condition = false;
            }
            else{condition = true;
                cout << "Not Found!\n";
            } 
        }while (condition);  
    }
           
       
    else if (choice == 3) { 
        bool condition = false;
        do{

            string name; cout << "Enter Name: "; cin >> name;
            vector<int> ids; // FIXED: declared ids
            char nameArr[50]; // FIXED: convert string to char[] for searchByName
            strncpy(nameArr, name.c_str(), 49); // FIXED
            nameArr[49] = '\0'; // FIXED
            if(fm.searchByName(nameArr, ids, fileChar)) { // FIXED: searchByName -> fm.searchByName
                for (int id : ids) {
                    int offset; // FIXED: declared offset
                    if (fm.searchByID(id, offset, fileChar)) { // FIXED: searchByID -> fm.searchByID
                        file.clear();
                        file.seekg(offset, ios::beg);
                        T record; record.Read((ifstream&)file);
                         record.display();
                         condition=false;
                    }
                }
            } else {    cout << "Not Found!\n"; condition = true;}
        
        }while (condition);
           
        }
        else if (choice == 4) {
            int id; cout << "Enter ID to delete: "; cin >> id;
            int offset; // FIXED: declared offset
            if(fm.searchByID(id, offset, fileChar)) { // FIXED: searchByID -> fm.searchByID
                fm.deleteByID(id, file, fileChar);
                cout << "Record Deleted.\n";
            } else cout << "Not Found!\n";
        }
        else if (choice == 5) {
    cout << "\n--- Displaying All Records ---\n";
    
    // which vector to use based on title
    vector<PrimaryIndex>* currentVector;
    if (title == "Medicine") currentVector = &medicinePrimaryIndex;
    else if (title == "Customer") currentVector = &customerPrimaryIndex;
    else currentVector = &salesPrimaryIndex;

    // if File is empty
    if (currentVector->empty()) {
        cout << "No records found in the system.\n";
    } else {
        
        for (const auto& entry : *currentVector) {
            file.clear();
            file.seekg(entry.offset, ios::beg);
            T record;
            record.Read((ifstream&)file);
            record.display(); 
            cout << "-----------------------\n";
        }
    }
}
    
        else if (choice == 6) {
            cout << "\n--- Displaying Top 5 Records  ---\n";
            vector<PrimaryIndex>* currentVector;
            if (title == "Medicine") currentVector = &medicinePrimaryIndex;
            else if (title == "Customer") currentVector = &customerPrimaryIndex;
            else currentVector = &salesPrimaryIndex;    
            if (currentVector->empty()) {
                cout << "No records found in the system.\n";
            } else {
                vector<PrimaryIndex> sortedVector = *currentVector;
                sort(sortedVector.begin(), sortedVector.end());
                int count = 0;
                for (const auto& entry : sortedVector) {
                    if (count++ >= 5) break; 
                    file.clear();
                    file.seekg(entry.offset , ios::beg);
                    T record;
                    record.Read((ifstream&)file);
                    record.display(); 
                    cout << "-----------------------\n";
                }
            }
        }
    } while (choice != 0);
}


int main() {
   loadAllIndexes();
    fstream medFile("../../data/medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("../../data/customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("../../data/sales.dat", ios::in | ios::out | ios::binary);
    int header = -1;
    if (!medFile) {
        medFile.open("../../data/medicine.dat", ios::out | ios::binary);
        medFile.write((char*)&header, sizeof(int));
    }
    if (!custFile) {
        custFile.open("../../data/customer.dat", ios::out | ios::binary);
        custFile.write((char*)&header, sizeof(int));
    }
    if (!salesFile) {
        salesFile.open("../../data/sales.dat", ios::out | ios::binary);
        salesFile.write((char*)&header, sizeof(int));
    }
    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    // PrimaryMap medPrimary, custPrimary, salesPrimary;
    // SecondaryMap medSecondary, custSecondary, salesSecondary;


    // loadData<Medicine>(medFile, medPrimary, medSecondary);
    // loadData<Customer>(custFile, custPrimary, custSecondary);
    // loadData<Sales>(salesFile, salesPrimary, salesSecondary);
cout << "DONE!"<<endl;
    // int mChoice;
    // do {
    //     cout << "\n1. Administration | 2. Sales Operations | 0. Exit\nChoice: "; 
    //     cin >> mChoice;
    //     if (mChoice == 1) {
    //         int sub; cout << "1. Medicines | 2. Customers: "; cin >> sub;
    //         if (sub == 1) entityMenu<Medicine>(medFile, 'M', "Medicine", FMed);
    //         else if (sub == 2) entityMenu<Customer>(custFile, 'C', "Customer", FCust);
    //     }
    //     // else if (mChoice == 2) {
    //     //     int sChoice;
    //     //     do {
    //     //         cout << "\n--- Sales Operations ---\n";
    //     //         cout << "1. Make a Sale | 2. View Sale by ID | 0. Back\nChoice: ";
    //     //         cin >> sChoice;

    //     //         if (sChoice == 1) { 
    //     //             Sales s; s.input(); 


    //     //             if (medPrimary.count(s.getMedicineID())) {
    //     //                 int medOffset = medPrimary[s.getMedicineID()];
    //     //                 medFile.clear();
    //     //                 medFile.seekg(medOffset + 9, ios::beg); 
    //     //                 Medicine m; m.Read((ifstream&)medFile);

    //     //                 if (m.getQuantity() >= s.getQuantity()) {
    //     //                     m.setQuantity(m.getQuantity() - s.getQuantity());
    //     //                     medFile.clear();
    //     //                     medFile.seekp(medOffset + 9, ios::beg);
    //     //                     m.Write((ofstream&)medFile); 

                        
    //     //                     FSales.insertRecord(s, salesFile,'S'); 
    //     //                     int offset = salesFile.tellp() - s.recordSize();
    //     //                     salesPrimary[s.getPrimaryKey()] = offset;
    //     //                     salesSecondary.insert({s.getSecondaryKey(), s.getPrimaryKey()});
    //     //                     cout << "Sale recorded and stock updated!\n";
    //     //                 } else cout << "Error: Not enough stock!\n";
    //     //             } else cout << "Error: Medicine ID not found!\n";
    //     //         } 
    //     //         else if (sChoice == 2) { 
    //     //             int sid; cout << "Enter Sale ID: "; cin >> sid;
                 
    //     //             if (salesPrimary.count(sid)) {
    //     //                 salesFile.clear();
    //     //                 salesFile.seekg(salesPrimary[sid] + 9, ios::beg);
    //     //                 Sales s; s.Read((ifstream&)salesFile); s.display();
    //     //             } else cout << "Sale not found!\n";
    //     //         }
    //     //     } while (sChoice != 0);
    //     // }
    // } while (mChoice != 0);

    medFile.close();
    custFile.close();
    salesFile.close();
    saveAllIndexes();
    return 0;
}
