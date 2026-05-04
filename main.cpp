#include "include/pharmacySystem.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readInteger(const string& prompt, int& value) {
    while (true) {
        cout << prompt;

        if (cin >> value) {
            string remainingInput;
            getline(cin, remainingInput);

            if (remainingInput.find_first_not_of(" \t\r") == string::npos) {
                return true;
            }
        } else {
            if (cin.eof()) {
                value = 0;
                cin.clear();
                return true;
            }

            clearInputBuffer();
        }

        cout << "Invalid input, please try again\n";
    }
}

int readMenuChoice(const string& prompt, int minimumValue, int maximumValue) {
    int choice;

    while (true) {
        readInteger(prompt, choice);

        if (choice >= minimumValue && choice <= maximumValue) {
            return choice;
        }

        cout << "Invalid input, please try again\n";
    }
}

string readText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (!value.empty()) {
            return value;
        }

        cout << "Invalid input, please try again\n";
    }
}

bool continueOperation() {
    cout << "\n1. Continue\n";
    cout << "0. Back\n";

    return readMenuChoice("Choice: ", 0, 1) == 1;
}

bool tryAgain() {
    cout << "\n1. Try again\n";
    cout << "0. Back\n";

    return readMenuChoice("Choice: ", 0, 1) == 1;
}

void copyNameToArray(const string& name, char nameArr[50]) {
    strncpy(nameArr, name.c_str(), 49);
    nameArr[49] = '\0';
}

template <typename T>
void readRecordInput(T& record) {
    while (true) {
        record.input();

        if (!cin.fail()) {
            return;
        }

        clearInputBuffer();
        cout << "Invalid input, please try again\n";
    }
}

template <typename T>
void entityMenu(fstream& file, char fileChar, string title, FileManager<T>& fm) {
    int choice;

    do {
        cout << "\n--- " << title << " Management ---\n";
        cout << "1. Add\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Update\n";
        cout << "5. Display All\n";
        cout << "6. Display Top 5\n";
        cout << "0. Back\n";

        choice = readMenuChoice("Choice: ", 0, 6);

        if (choice == 1) {
            bool condition = true;

            while (condition) {
                T record;
                readRecordInput(record);

                fm.insertRecord(record, file, fileChar);
                cout << "Record added successfully.\n";

                condition = continueOperation();
            }
        } else if (choice == 2) {
            int sub;

            do {
                cout << "\n--- " << title << " Search ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1) {
                    bool condition = true;

                    while (condition) {
                        int id;
                        int offset;

                        readInteger("Enter ID: ", id);

                        if (fm.searchByID(id, offset, fileChar)) {
                            file.clear();
                            file.seekg(offset, ios::beg);

                            T record;
                            record.Read(file);
                            record.display();

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                } else if (sub == 2) {
                    bool condition = true;

                    while (condition) {
                        string name = readText("Enter Name: ");
                        vector<int> ids;
                        char nameArr[50];
                        bool recordFound = false;

                        copyNameToArray(name, nameArr);

                        if (fm.searchByName(nameArr, ids, fileChar)) {
                            for (int id : ids) {
                                int offset;

                                if (fm.searchByID(id, offset, fileChar)) {
                                    file.clear();
                                    file.seekg(offset, ios::beg);

                                    T record;
                                    record.Read(file);
                                    record.display();
                                    cout << "-----------------------\n";

                                    recordFound = true;
                                }
                            }
                        }

                        if (recordFound) {
                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        } else if (choice == 3) {
            int sub;

            do {
                cout << "\n--- " << title << " Delete ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1) {
                    bool condition = true;

                    while (condition) {
                        int id;
                        int offset;

                        readInteger("Enter ID to delete: ", id);

                        if (fm.searchByID(id, offset, fileChar)) {
                            fm.deleteByID(id, file, fileChar);
                            cout << "Record deleted successfully.\n";

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                } else if (sub == 2) {
                    bool condition = true;

                    while (condition) {
                        string name = readText("Enter Name to delete: ");
                        vector<int> ids;
                        char nameArr[50];

                        copyNameToArray(name, nameArr);

                        if (fm.searchByName(nameArr, ids, fileChar)) {
                            fm.deleteByName(nameArr, file, fileChar);
                            cout << "Record deleted successfully.\n";

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        } else if (choice == 4) {
            int sub;

            do {
                cout << "\n--- " << title << " Update ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1) {
                    bool condition = true;

                    while (condition) {
                        int id;
                        int offset;

                        readInteger("Enter ID to update: ", id);

                        if (fm.searchByID(id, offset, fileChar)) {
                            file.clear();
                            file.seekg(offset, ios::beg);

                            T oldRecord;
                            oldRecord.Read(file);
                            cout << "\nCurrent Record:\n";
                            oldRecord.display();

                            cout << "Enter updated record data:\n";
                            T record;
                            readRecordInput(record);

                            fm.updateByID(id, record, file, fileChar);
                            cout << "Record updated successfully.\n";

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                } else if (sub == 2) {
                    bool condition = true;

                    while (condition) {
                        string name = readText("Enter Name to update: ");
                        vector<int> ids;
                        char nameArr[50];
                        bool recordFound = false;

                        copyNameToArray(name, nameArr);

                        if (fm.searchByName(nameArr, ids, fileChar)) {
                            cout << "\nCurrent Record(s):\n";

                            for (int id : ids) {
                                int offset;

                                if (fm.searchByID(id, offset, fileChar)) {
                                    file.clear();
                                    file.seekg(offset, ios::beg);

                                    T oldRecord;
                                    oldRecord.Read(file);
                                    oldRecord.display();
                                    cout << "-----------------------\n";

                                    recordFound = true;
                                }
                            }
                        }

                        if (recordFound) {
                            cout << "Enter updated record data:\n";
                            T record;
                            readRecordInput(record);

                            fm.updateByName(nameArr, record, file, fileChar);
                            cout << "Record updated successfully.\n";

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        } else if (choice == 5) {
            bool condition = true;

            while (condition) {
                cout << "\n--- Displaying All " << title << " Records ---\n";

                vector<PrimaryIndex>* currentVector;
                if (title == "Medicine") {
                    currentVector = &medicinePrimaryIndex;
                } else if (title == "Customer") {
                    currentVector = &customerPrimaryIndex;
                } else {
                    currentVector = &salesPrimaryIndex;
                }

                if (currentVector->empty()) {
                    cout << "No records found in the system.\n";
                } else {
                    for (const auto& entry : *currentVector) {
                        file.clear();
                        file.seekg(entry.offset, ios::beg);

                        T record;
                        record.Read(file);
                        record.display();
                        cout << "-----------------------\n";
                    }
                }

                condition = continueOperation();
            }
        } else if (choice == 6) {
            bool condition = true;

            while (condition) {
                cout << "\n--- Displaying Top 5 " << title << " Records ---\n";

                vector<PrimaryIndex>* currentVector;
                if (title == "Medicine") {
                    currentVector = &medicinePrimaryIndex;
                } else if (title == "Customer") {
                    currentVector = &customerPrimaryIndex;
                } else {
                    currentVector = &salesPrimaryIndex;
                }

                if (currentVector->empty()) {
                    cout << "No records found in the system.\n";
                } else {
                    vector<PrimaryIndex> sortedVector = *currentVector;
                    sort(sortedVector.begin(), sortedVector.end());

                    int count = 0;
                    for (const auto& entry : sortedVector) {
                        if (count++ >= 5) {
                            break;
                        }

                        file.clear();
                        file.seekg(entry.offset, ios::beg);

                        T record;
                        record.Read(file);
                        record.display();
                        cout << "-----------------------\n";
                    }
                }

                condition = continueOperation();
            }
        }
    } while (choice != 0);
}

int main() {
    loadAllIndexes();

    fstream medFile("data/medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("data/customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("data/sales.dat", ios::in | ios::out | ios::binary);

    int header = -1;

    if (!medFile) {
        medFile.clear();
        medFile.open("data/medicine.dat", ios::out | ios::binary);
        medFile.write((char*)&header, sizeof(int));
        medFile.close();
        medFile.open("data/medicine.dat", ios::in | ios::out | ios::binary);
    }

    if (!custFile) {
        custFile.clear();
        custFile.open("data/customer.dat", ios::out | ios::binary);
        custFile.write((char*)&header, sizeof(int));
        custFile.close();
        custFile.open("data/customer.dat", ios::in | ios::out | ios::binary);
    }

    if (!salesFile) {
        salesFile.clear();
        salesFile.open("data/sales.dat", ios::out | ios::binary);
        salesFile.write((char*)&header, sizeof(int));
        salesFile.close();
        salesFile.open("data/sales.dat", ios::in | ios::out | ios::binary);
    }

    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    int mChoice;

    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Administration\n";
        cout << "2. Sales Operations\n";
        cout << "0. Exit\n";

        mChoice = readMenuChoice("Choice: ", 0, 2);

        if (mChoice == 1) {
            int sub;

            do {
                cout << "\n--- Administration ---\n";
                cout << "1. Medicines\n";
                cout << "2. Customers\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1) {
                    entityMenu<Medicine>(medFile, 'M', "Medicine", FMed);
                } else if (sub == 2) {
                    entityMenu<Customer>(custFile, 'C', "Customer", FCust);
                }
            } while (sub != 0);
        } else if (mChoice == 2) {
            int sChoice;

            do {
                cout << "\n--- Sales Operations ---\n";
                cout << "1. Make a Sale\n";
                cout << "2. View Sale by ID\n";
                cout << "0. Back\n";

                sChoice = readMenuChoice("Choice: ", 0, 2);

                if (sChoice == 1) {
                    bool condition = true;

                    while (condition) {
                        Sales s;
                        readRecordInput(s);

                        int medOffset = GetOffset(s.getMedicineID(), 'M');

                        if (medOffset != -1) {
                            medFile.clear();
                            // FIX: active records start at medOffset; +9 points inside the record body
                            medFile.seekg(medOffset, ios::beg);

                            Medicine m;
                            m.Read(medFile);

                            if (m.getQuantity() >= s.getQuantity()) {
                                m.setQuantity(m.getQuantity() - s.getQuantity());

                                medFile.clear();
                                medFile.seekp(medOffset, ios::beg);
                                m.Write(medFile);

                                FSales.insertRecord(s, salesFile, 'S');
                                cout << "Sale completed successfully. Stock updated.\n";
                            } else {
                                cout << "Invalid input, please try again\n";
                                cout << "Available quantity: " << m.getQuantity() << "\n";
                            }

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                } else if (sChoice == 2) {
                    bool condition = true;

                    while (condition) {
                        int sid;
                        int offset;

                        readInteger("Enter Sale ID: ", sid);

                        if (FSales.searchByID(sid, offset, 'S')) {
                            salesFile.clear();
                            salesFile.seekg(offset, ios::beg);

                            Sales s;
                            s.Read(salesFile);
                            s.display();

                            condition = continueOperation();
                        } else {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sChoice != 0);
        }
    } while (mChoice != 0);

    medFile.close();
    custFile.close();
    salesFile.close();

    saveAllIndexes();
    return 0;
}
