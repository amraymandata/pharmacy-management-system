#include "include/pharmacySystem.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cstring>

using namespace std;

template <typename T>
void entityMenu(fstream &file, char fileChar, string title, FileManager<T> &fm)
{
    int choice;
    do
    {
        cout << "\n--- " << title << " Management ---\n";
        cout << "1. Add | 2. Search (ID) | 3. Search (Name) | 4. Delete | 5. Display All | 6. Display Top 5 | 0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            T record;
            record.input();
            fm.insertRecord(record, file, fileChar); //
            cout << "Record Added.\n";
        }
        else if (choice == 2)
        {
            bool condition = false;
            do
            {
                int id;
                cout << "Enter ID: ";
                cin >> id;
                int offset;
                if (fm.searchByID(id, offset, fileChar))
                {
                    file.clear();
                    file.seekg(offset, ios::beg);
                    T record;
                    record.Read((ifstream &)file);
                    record.display();
                    condition = false;
                }
                else
                {
                    condition = true;
                    cout << "Not Found!\n";
                }
            } while (condition);
        }

        else if (choice == 3)
        {
            bool condition = false;
            do
            {

                string name;
                cout << "Enter Name: ";
                cin >> name;
                vector<int> ids;
                char nameArr[50];
                strncpy(nameArr, name.c_str(), 49);
                nameArr[49] = '\0';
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
                            record.Read((ifstream &)file);
                            record.display();
                            condition = false;
                        }
                    }
                }
                else
                {
                    cout << "Not Found!\n";
                    condition = true;
                }

            } while (condition);
        }
        else if (choice == 4)
        {
            int id;
            cout << "Enter ID to delete: ";
            cin >> id;
            int offset;
            if (fm.searchByID(id, offset, fileChar))
            {
                fm.deleteByID(id, file, fileChar);
                cout << "Record Deleted.\n";
            }
            else
                cout << "Not Found!\n";
        }
        else if (choice == 5)
        {
            cout << "\n--- Displaying All Records ---\n";

            // which vector to use based on title
            vector<PrimaryIndex> *currentVector;
            if (title == "Medicine")
                currentVector = &medicinePrimaryIndex;
            else if (title == "Customer")
                currentVector = &customerPrimaryIndex;
            else
                currentVector = &salesPrimaryIndex;

            // if File is empty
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
                    record.Read((ifstream &)file);
                    record.display();
                    cout << "-----------------------\n";
                }
            }
        }

        else if (choice == 6)
        {
            cout << "\n--- Displaying Top 5 Records  ---\n";
            vector<PrimaryIndex> *currentVector;
            if (title == "Medicine")
                currentVector = &medicinePrimaryIndex;
            else if (title == "Customer")
                currentVector = &customerPrimaryIndex;
            else
                currentVector = &salesPrimaryIndex;
            if (currentVector->empty())
            {
                cout << "No records found in the system.\n";
            }
            else
            {
                vector<PrimaryIndex> sortedVector = *currentVector;
                sort(sortedVector.begin(), sortedVector.end());
                int count = 0;
                for (const auto &entry : sortedVector)
                {
                    if (count++ >= 5)
                        break;
                    file.clear();
                    file.seekg(entry.offset, ios::beg);
                    T record;
                    record.Read((ifstream &)file);
                    record.display();
                    cout << "-----------------------\n";
                }
            }
        }
    } while (choice != 0);
}

int main()
{
    loadAllIndexes();
    fstream medFile("medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("sales.dat", ios::in | ios::out | ios::binary);
    int header = -1;
    if (!medFile)
    {
        medFile.open("medicine.dat", ios::out | ios::binary);
        medFile.write((char *)&header, sizeof(int));
    }
    if (!custFile)
    {
        custFile.open("customer.dat", ios::out | ios::binary);
        custFile.write((char *)&header, sizeof(int));
    }
    if (!salesFile)
    {
        salesFile.open("sales.dat", ios::out | ios::binary);
        salesFile.write((char *)&header, sizeof(int));
    }

    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    int mChoice;
    do
    {
        cout << "\n1. Administration | 2. Sales Operations | 0. Exit\nChoice: ";
        cin >> mChoice;
        if (mChoice == 1)
        {
            int sub;
            cout << "1. Medicines | 2. Customers: ";
            cin >> sub;
            if (sub == 1)
                entityMenu<Medicine>(medFile, 'M', "Medicine", FMed);
            else if (sub == 2)
                entityMenu<Customer>(custFile, 'C', "Customer", FCust);
        }
        else if (mChoice == 2)
        {
            int sChoice;
            do
            {
                cout << "\n--- Sales Operations ---\n";
                cout << "1. Make a Sale | 2. View Sale by ID | 0. Back\nChoice: ";
                cin >> sChoice;

                if (sChoice == 1)
                {
                    Sales s;
                    s.input(); // بنطلب بيانات البيعة (ID الدواء، الكمية، إلخ)

                    // 1. التأكد من وجود الدواء باستخدام GetOffset الجاهزة
                    int medOffset = GetOffset(s.getMedicineID(), 'M');

                    if (medOffset != -1)
                    {
                        medFile.clear();
                        medFile.seekg(medOffset + 9, ios::beg);
                        Medicine m;
                        m.Read((ifstream &)medFile);

                        // 2. التحقق من توافر الكمية
                        if (m.getQuantity() >= s.getQuantity())
                        {
                            // تحديث كمية الدواء في المخزن
                            m.setQuantity(m.getQuantity() - s.getQuantity());
                            medFile.clear();
                            medFile.seekp(medOffset + 9, ios::beg);
                            m.Write((ofstream &)medFile);

                            // 3. تسجيل البيعة فعلياً في ملف المبيعات
                            FSales.insertRecord(s, salesFile, 'S');

                            // ملاحظة: insertRecord جواها بتنادي AddToPrimaryIndex و AddToSecondaryIndex
                            // فمش محتاجين نحدث الفهارس يدوي هنا.

                            cout << "Sale successful! Stock updated.\n";
                        }
                        else
                        {
                            cout << "Error: Not enough stock! Available: " << m.getQuantity() << endl;
                        }
                    }
                    else
                    {
                        cout << "Error: Medicine ID not found!\n";
                    }
                }
                else if (sChoice == 2)
                { // البحث عن بيعة سابقة
                    int sid;
                    cout << "Enter Sale ID: ";
                    cin >> sid;
                    int offset = GetOffset(sid, 'S'); // البحث في فهرس المبيعات

                    if (offset != -1)
                    {
                        salesFile.clear();
                        salesFile.seekg(offset, ios::beg);
                        Sales s;
                        s.Read((ifstream &)salesFile);
                        s.display();
                    }
                    else
                    {
                        cout << "Sale record not found!\n";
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