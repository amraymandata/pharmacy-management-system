#include "include/pharmacySystem.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

<<<<<<< HEAD
typedef map<int, int> PrimaryMap; 
typedef multimap<string, int> SecondaryMap;


template <typename T>
void loadData(fstream& file, PrimaryMap& primary, SecondaryMap& secondary) {
=======
typedef map<int, int> PrimaryIndex; 
typedef multimap<string, int> SecondaryIndex;


template <typename T>
void loadData(fstream& file, PrimaryIndex& primary, SecondaryIndex& secondary) {
>>>>>>> origin/ziad-gomaa-main
    if (!file.is_open()) return;
    primary.clear();
    secondary.clear();
    file.clear();
    file.seekg(sizeof(int), ios::beg); 

    while (true) {
        int offset = file.tellg();
        char mark;
        if (!file.read(&mark, 1)) break; 

        int nextFree, bodySize;
        file.read((char*)&nextFree, sizeof(int));
        file.read((char*)&bodySize, sizeof(int));

        if (mark == 'A') { 
            T record;
            record.Read((ifstream&)file); 
            primary[record.getPrimaryKey()] = offset;
            secondary.insert({record.getSecondaryKey(), record.getPrimaryKey()});
        } else {
            file.seekg(bodySize, ios::cur); 
        }
    }
}


template <typename T>
void entityMenu(fstream& file, PrimaryIndex& primary, SecondaryIndex& secondary, string title) {
    int choice;
    do {
        cout << "\n--- " << title << " Management ---\n";
        cout << "1. Add | 2. Search (ID) | 3. Search (Name) | 4. Delete | 6. Display All | 0. Back\n";
        cout << "Choice: "; cin >> choice;

        if (choice == 1) { 
            T record; record.input();
           
            cout << "Record added to memory (Primary Key: " << record.getPrimaryKey() << ")\n";
        } 
        else if (choice == 2) { 
            int id; cout << "Enter ID: "; cin >> id;
            if (primary.count(id)) {
                file.clear();
                file.seekg(primary[id] + 9, ios::beg); 
                T m; m.Read((ifstream&)file); m.display();
            } else cout << "Not Found!\n";
        }
        else if (choice == 6) { 
            for (map<int, int>::iterator it = primary.begin(); it != primary.end(); ++it) {
                file.clear();
                file.seekg(it->second + 9, ios::beg);
                T m; m.Read((ifstream&)file); m.display();
            }
        }
    } while (choice != 0);
}


int main() {
   
    fstream medFile("medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("sales.dat", ios::in | ios::out | ios::binary);
    

    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    PrimaryIndex medPrimary, custPrimary, salesPrimary;
    SecondaryIndex medSecondary, custSecondary, salesSecondary;


    loadData<Medicine>(medFile, medPrimary, medSecondary);
    loadData<Customer>(custFile, custPrimary, custSecondary);
    loadData<Sales>(salesFile, salesPrimary, salesSecondary);

    int mChoice;
    do {
        cout << "\n1. Administration | 2. Sales Operations | 0. Exit\nChoice: "; cin >> mChoice;
        if (mChoice == 1) {
            int sub; cout << "1. Medicines | 2. Customers: "; cin >> sub;
<<<<<<< HEAD
            if (sub == 1) entityMenu<Medicine>(medFile, medPrimary, medSecondary, "Medicine", FMed);
            else if (sub == 2) entityMenu<Customer>(custFile, custPrimary, custSecondary, "Customer", FCust);
=======
            if (sub == 1) entityMenu<Medicine>(medFile, medPrimary, medSecondary, "Medicine");
            int sChoice;
            do {
                cout << "1. Make a Sale | 2. View Sale by ID | 0. Back\nChoice: ";
                cin >> sChoice;

                if (sChoice == 1) { 
                    Sales s; s.input(); 


                    if (medPrimary.count(s.getMedicineID())) {
                        int medOffset = medPrimary[s.getMedicineID()];
                        medFile.clear();
                        medFile.seekg(medOffset + 9, ios::beg); 
                        Medicine m; m.Read((ifstream&)medFile);

                        if (m.getQuantity() >= s.getQuantity()) {
                            m.setQuantity(m.getQuantity() - s.getQuantity());
                            medFile.clear();
                            medFile.seekp(medOffset + 9, ios::beg);
                            m.Write((ofstream&)medFile); 

                        
                            FSales.insertRecord(s, salesFile,'S'); 
<<<<<<< HEAD
                            int offset = salesFile.tellp() - s.recordSize();
                            salesPrimary[s.getPrimaryKey()] = offset;
                            salesSecondary.insert({s.getSecondaryKey(), s.getPrimaryKey()});
=======
>>>>>>> origin/ziad-gomaa-main
                            cout << "Sale recorded and stock updated!\n";
                        } else cout << "Error: Not enough stock!\n";
                    } else cout << "Error: Medicine ID not found!\n";
                } 
                else if (sChoice == 2) { 
                    int sid; cout << "Enter Sale ID: "; cin >> sid;
                 
                    if (salesPrimary.count(sid)) {
                        salesFile.clear();
                        salesFile.seekg(salesPrimary[sid] + 9, ios::beg);
                        Sales s; s.Read((ifstream&)salesFile); s.display();
                    } else cout << "Sale not found!\n";
                }
            } while (sChoice != 0);
        }
    } while (mChoice != 0);

    medFile.close();
    custFile.close();
    salesFile.close();
    return 0;
}
