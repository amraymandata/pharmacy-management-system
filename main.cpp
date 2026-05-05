#include "include/pharmacySystem.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <type_traits>
#include <vector>
#include <ctime>
using namespace std;
int readMenuChoice(const string &prompt, int minimumValue, int maximumValue)
{
    int choice;
    while (true)
    {
        if (cin >> choice)
        {
            if (choice >= minimumValue && choice <= maximumValue)
            {
                return choice;
            }
            cout << "Invalid input, please try again\n";
            cout << "Enter number:\n";
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, please try again\n";
            cout << "Enter number:\n";
        }
    }
}
bool continueOperation()
{
    cout << "\n1. Continue\n";
    cout << "0. Back\n";

    return readMenuChoice("Choice: ", 0, 1) == 1;
}
bool tryAgain()
{
    cout << "\n1. Try again\n";
    cout << "0. Back\n";

    return readMenuChoice("Choice: ", 0, 1) == 1;
}
void copyNameToArray(const string &name, char nameArr[50])
{
    strncpy(nameArr, name.c_str(), 49);
    nameArr[49] = '\0';
}
string getCurrentDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char date[11];
    sprintf(date, "%02d/%02d/%04d", ltm->tm_mday, ltm->tm_mon + 1, ltm->tm_year + 1900);
    return string(date);
}
bool isIDUnique(int id, char fileChar, FileManager<Medicine> &FMed, FileManager<Customer> &FCust)
{
    int offset;
    switch (fileChar)
    {
    case 'M':
        return !FMed.searchByID(id, offset, fileChar);
    case 'C':
        return !FCust.searchByID(id, offset, fileChar);
    default:
        return false;
    }
}
template <typename T>
void entityMenu(fstream &file, char fileChar, FileManager<T> &fm)
{
    int choice;
    string title;
    switch (fileChar)
    {
    case 'C':
        title = "Customer";
        break;

    case 'M':
        title = "Medicine";
        break;
    }
    do
    {
        cout << "\n--- " << title << " Management ---\n";
        cout << "1. Add\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Update\n";
        cout << "5. Display All\n";
        cout << "6. Display Top 5\n";
        cout << "0. Back\n";

        choice = readMenuChoice("Choice: ", 0, 6);

        if (choice == 1)
        {
            bool condition = true;

            while (condition)
            {
                T record;
                record.input();
                int id = record.getPrimaryKey();
                int offset;
                if (fm.searchByID(id, offset, fileChar))
                {
                    cout << "ID already exists. Try again.\n";
                    condition = tryAgain();
                    continue;
                }
                fm.insertRecord(record, file, fileChar);
                cout << "Record added successfully.\n";

                condition = continueOperation();
            }
        }
        else if (choice == 2)
        {
            int sub;

            do
            {
                cout << "\n--- " << title << " Search ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1)
                {
                    bool condition = true;

                    while (condition)
                    {
                        int id;
                        int offset;

                        cout << "Enter ID: ";
                        cin >> id;

                        if (fm.searchByID(id, offset, fileChar))
                        {
                            file.clear();
                            file.seekg(offset, ios::beg);

                            T record;
                            record.Read(file);
                            record.display();

                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
                else if (sub == 2)
                {
                    bool condition = true;

                    while (condition)
                    {
                        string name;
                        cout << "Enter Name: ";
                        cin.ignore();
                        getline(cin, name);
                        vector<int> ids;
                        char nameArr[50];
                        bool recordFound = false;
                        copyNameToArray(name, nameArr);
                        if (fm.searchByName(nameArr, ids, fileChar))
                        {
                            for (int id : ids)
                            {
                                int offset;

                                if (fm.searchByID(id, offset, fileChar))
                                {
                                    file.clear();
                                    file.seekg(offset, ios::beg);

                                    T record;
                                    record.Read(file);
                                    record.display();
                                    cout << "-----------------------\n";

                                    recordFound = true;
                                }
                            }
                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        }
        else if (choice == 3)
        {
            int sub;

            do
            {
                cout << "\n--- " << title << " Delete ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1)
                {
                    bool condition = true;
                    while (condition)
                    {
                        int id;
                        int offset;
                        cin >> id;
                        if (fm.searchByID(id, offset, fileChar))
                        {
                            fm.deleteByID(id, file, fileChar);
                            cout << "Record deleted successfully.\n";
                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
                else if (sub == 2)
                {
                    bool condition = true;
                    while (condition)
                    {
                        string name;
                        cin.ignore();
                        getline(cin, name);
                        vector<int> ids;
                        char nameArr[50];
                        copyNameToArray(name, nameArr);
                        if (fm.searchByName(nameArr, ids, fileChar))
                        {
                            fm.deleteByName(nameArr, file, fileChar);
                            cout << "Record deleted successfully.\n";
                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        }
        else if (choice == 4)
        {
            int sub;

            do
            {
                cout << "\n--- " << title << " Update ---\n";
                cout << "1. By ID\n";
                cout << "2. By Name\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1)
                {
                    bool condition = true;

                    while (condition)
                    {
                        int id;
                        int offset;

                        cin >> id;

                        if (fm.searchByID(id, offset, fileChar))
                        {
                            file.clear();
                            file.seekg(offset, ios::beg);

                            T oldRecord;
                            oldRecord.Read(file);
                            cout << "\nCurrent Record:\n";
                            oldRecord.display();

                            cout << "Enter updated record data:\n";
                            T record;
                            record.input();

                            fm.updateByID(id, record, file, fileChar);
                            cout << "Record updated successfully.\n";

                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
                else if (sub == 2)
                {
                    bool condition = true;

                    while (condition)
                    {
                        string name;
                        cout << "Enter Name to update: ";
                        cin.ignore();
                        getline(cin, name);
                        vector<int> ids;
                        char nameArr[50];
                        bool recordFound = false;

                        copyNameToArray(name, nameArr);

                        if (fm.searchByName(nameArr, ids, fileChar))
                        {
                            cout << "\nCurrent Record(s):\n";

                            for (int id : ids)
                            {
                                int offset;

                                if (fm.searchByID(id, offset, fileChar))
                                {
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

                        if (recordFound)
                        {
                            cout << "Enter updated record data:\n";
                            T record;
                            record.input();
                            fm.updateByName(nameArr, record, file, fileChar);
                            cout << "Record updated successfully.\n";
                            condition = continueOperation();
                        }
                        else
                        {
                            cout << "Record not found\n";
                            condition = tryAgain();
                        }
                    }
                }
            } while (sub != 0);
        }
        else if (choice == 5)
        {
            bool condition = true;
            while (condition)
            {
                cout << "\n--- Displaying All " << title << " Records ---\n";
                vector<PrimaryIndex> *currentVector;
                if (fileChar == 'M')
                {
                    currentVector = &medicinePrimaryIndex;
                }
                else if (fileChar == 'C')
                {
                    currentVector = &customerPrimaryIndex;
                }
                if (currentVector->empty())
                {
                    cout << "No records found in the system.\n";
                }
                else
                {
                    for (const auto &entry : *currentVector)
                    {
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
        else if (choice == 6)
        {
            bool condition = true;

            while (condition)
            {
                cout << "\n--- Displaying Top 5 " << title << " Records ---\n";

                file.clear();
                file.seekg(sizeof(int), ios::beg);

                int count = 0;

                while (count < 5 && file.good())
                {
                    char ch;

                    if (!file.read(&ch, sizeof(char)))
                        break;

                    if (ch == '*')
                    {
                        int next, size;

                        file.read((char *)&next, sizeof(int));
                        file.read((char *)&size, sizeof(int));

                        file.seekg(size - 9, ios::cur);
                        continue;
                    }

                    if (ch == '#')
                    {
                        while (ch == '#' && file.read(&ch, sizeof(char)))
                            ;

                        if (!file)
                            break;

                        file.seekg(-1, ios::cur);
                        continue;
                    }
                    file.seekg(-1, ios::cur);
                    T record;
                    record.Read(file);
                    record.display();

                    cout << "-----------------------\n";
                    count++;
                }
            }
        }
    }
}

int main()
{
    loadAllIndexes();
    fstream medFile("data/medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("data/customer.dat", ios::in | ios::out | ios::binary);
    int header = -1;
    if (!medFile)
    {
        medFile.clear();
        medFile.open("data/medicine.dat", ios::out | ios::binary);
        medFile.write((char *)&header, sizeof(int));
        medFile.close();
        medFile.open("data/medicine.dat", ios::in | ios::out | ios::binary);
    }
    if (!custFile)
    {
        custFile.clear();
        custFile.open("data/customer.dat", ios::out | ios::binary);
        custFile.write((char *)&header, sizeof(int));
        custFile.close();
        custFile.open("data/customer.dat", ios::in | ios::out | ios::binary);
    }
    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    int mChoice;
    do
    {
        cout << "\n--- Administration ---\n";
        cout << "1. Medicines\n";
        cout << "2. Customers\n";
        cout << "0. Exit\n";
        mChoice = readMenuChoice("Choice: ", 0, 2);
        if (mChoice == 1)
        {
            entityMenu<Medicine>(medFile, 'M', FMed);
        }
        else if (mChoice == 2)
        {
            entityMenu<Customer>(custFile, 'C', FCust);
        }
    } while (mChoice != 0);
    medFile.close();
    custFile.close();
    saveAllIndexes();
    return 0;
}