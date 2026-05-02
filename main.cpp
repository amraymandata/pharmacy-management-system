#include "include/pharmacySystem.h"
#include <fstream>
#include <iostream>
#include <map>

using namespace std;


map<int, long> primaryIndex; 

int main() {
    FileManager FM; 
int C;
    fstream file("medicine.dat", ios::in | ios::out | ios::app | ios::binary);
    cout<<"welcome to pharmacy management system\n";
    cout<<"enter 1 to For medicine management\n";
    cout<<"enter 2 to For customer management\n";
    cin>>C;
    if (file.is_open()) {
        switch(C){
            case 1:
    int choice;
        do {
            cout<<"-------------------------------\n";
            cout << "\n--- Pharmacy Management System ---\n";
            cout << "1. Add Medicine\n";
            cout << "2. Search Medicine by ID\n";
            cout << "3. Delete Medicine\n";
            cout<<  "4.update medicine\n";
            cout << "0. Exit\n";
            cout<<"-------------------------------\n";
            cout << "Enter choice: ";
         
            cin >> choice;

            if (choice == 1) {
                Medicine m;
           
                m.input(); 

       
                file.seekp(0, ios::end);        
                long offset = file.tellp();     
                
               
                FM.insertRecord(m, file); 

          
                primaryIndex[m.getPrimaryKey()] = offset;
         
            } 
            else if (choice == 2) {
                int id;
                cout << "Enter ID to search: "; cin >> id;

                int offset;
                if (FM.searchByID(id, offset)) {
                    std::ifstream inFile("medicine.dat", ios::in | ios::binary);
                    if (!inFile) {
                        cout << "Error opening file for reading!\n";
                    } else {
                        inFile.seekg(offset, ios::beg);
                        Medicine m;
                        m.Read(inFile);
                        m.display();
                    }
                } else {
                    cout << "Medicine not found in Index!\n";
                }
            }
          
            else if (choice == 3) {
                int id;
                cout << "Enter ID to delete: "; cin >> id;
                int offset;
                if (FM.searchByID(id, offset)) {
                    FM.deleteByID(id, file);
                    primaryIndex.erase(id); 
                    cout << "Medicine deleted successfully.\n";
                } else {
                    cout << "Medicine not found in Index!\n";
                }
            }
        } while (choice != 0);
                
         break;
            case 2:
                    cout<<"customer management :\n";
            
                    
                break;
            default:
                cout<<"invalid choice\n";
        }
        
        file.close();
     } else {
        cout << "Error opening file!\n";
        return 1;
    }

    return 0;
}