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

void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readInteger(const string &prompt, int &value)
{
    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            string remainingInput;
            getline(cin, remainingInput);

            if (remainingInput.find_first_not_of(" \t\r") == string::npos)
            {
                return true;
            }
        }
        else
        {
            if (cin.eof())
            {
                value = 0;
                cin.clear();
                return true;
            }

            clearInputBuffer();
        }

        cout << "Invalid input, please try again\n";
    }
}

int readMenuChoice(const string &prompt, int minimumValue, int maximumValue)
{
    int choice;

    while (true)
    {
        readInteger(prompt, choice);

        if (choice >= minimumValue && choice <= maximumValue)
        {
            return choice;
        }

        cout << "Invalid input, please try again\n";
    }
}

string readText(const string &prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (!value.empty())
        {
            return value;
        }

        cout << "Invalid input, please try again\n";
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

bool isIDUnique(int id, char fileChar, FileManager<Medicine> &FMed, FileManager<Customer> &FCust, FileManager<Sales> &FSales)
{
    int offset;
    switch (fileChar)
    {
    case 'M':
        return !FMed.searchByID(id, offset, fileChar);
    case 'C':
        return !FCust.searchByID(id, offset, fileChar);
    case 'S':
        return !FSales.searchByID(id, offset, fileChar);
    default:
        return false;
    }
}

vector<Medicine> searchMedicinesByName(const string &name, fstream &file, FileManager<Medicine> &fm)
{
    vector<Medicine> results;
    vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);

    if (fm.searchByName(nameArr, ids, 'M'))
    {
        for (int id : ids)
        {
            int offset;
            if (fm.searchByID(id, offset, 'M'))
            {
                file.clear();
                file.seekg(offset, ios::beg);
                Medicine m;
                m.Read(file);
                results.push_back(m);
            }
        }
    }
    return results;
}

int chooseMedicineFromList(const vector<Medicine> &medicines)
{
    if (medicines.empty())
        return -1;

    cout << "\nAvailable medicines:\n";
    for (size_t i = 0; i < medicines.size(); ++i)
    {
        cout << (i + 1) << ". ";
        medicines[i].display();
    }

    int choice;
    while (true)
    {
        readInteger("Choose medicine by number (1-" + to_string(medicines.size()) + "): ", choice);
        if (choice >= 1 && choice <= (int)medicines.size())
        {
            return medicines[choice - 1].getMedicineID();
        }
        cout << "Invalid choice. Try again.\n";
    }
}

vector<Customer> searchCustomersByName(const string &name, fstream &file, FileManager<Customer> &fm)
{
    vector<Customer> results;
    vector<int> ids;
    char nameArr[50];
    copyNameToArray(name, nameArr);

    if (fm.searchByName(nameArr, ids, 'C'))
    {
        for (int id : ids)
        {
            int offset;
            if (fm.searchByID(id, offset, 'C'))
            {
                file.clear();
                file.seekg(offset, ios::beg);
                Customer c;
                c.Read(file);
                results.push_back(c);
            }
        }
    }
    return results;
}

int chooseCustomerFromList(const vector<Customer> &customers)
{
    if (customers.empty())
        return -1;

    cout << "\nMatching customers:\n";
    for (size_t i = 0; i < customers.size(); ++i)
    {
        cout << (i + 1) << ". ";
        customers[i].display();
    }

    int choice;
    while (true)
    {
        readInteger("Choose customer by number (1-" + to_string(customers.size()) + "): ", choice);
        if (choice >= 1 && choice <= (int)customers.size())
        {
            return customers[choice - 1].getCustomerID();
        }
        cout << "Invalid choice. Try again.\n";
    }
}

Customer createNewCustomer(int id, FileManager<Customer> &fm, fstream &file)
{
    Customer c;
    c.setCustomerID(id);
    cout << "Enter customer details:\n";
    string name = readText("Customer Name: ");
    c.setCustomerName(name);
    string phone = readText("Phone: ");
    c.setPhone(phone);
    string address = readText("Address: ");
    c.setAddress(address);
    c.setBalance(0.0); // New customer starts with 0 balance
    return c;
}

void preserveUpdateByIdFields(Medicine &record, const Medicine &oldRecord)
{
    record.setMedicineID(oldRecord.getMedicineID());
}

void preserveUpdateByIdFields(Customer &record, const Customer &oldRecord)
{
    record.setCustomerID(oldRecord.getCustomerID());
}

void preserveUpdateByNameFields(Medicine &record, const Medicine &oldRecord)
{
    record.setMedicineID(oldRecord.getMedicineID());
    record.setMedicineName(oldRecord.getMedicineName());
}

void preserveUpdateByNameFields(Customer &record, const Customer &oldRecord)
{
    record.setCustomerID(oldRecord.getCustomerID());
    record.setCustomerName(oldRecord.getCustomerName());
}

template <typename T>
void readRecordInput(T &record)
{
    while (true)
    {
        record.input();

        if (!cin.fail())
        {
            return;
        }

        clearInputBuffer();
        cout << "Invalid input, please try again\n";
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
                readRecordInput(record);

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

                        readInteger("Enter ID: ", id);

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
                        string name = readText("Enter Name: ");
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
                        }

                        if (recordFound)
                        {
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

                        readInteger("Enter ID to delete: ", id);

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
                        string name = readText("Enter Name to delete: ");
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

                        readInteger("Enter ID to update: ", id);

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
                            readRecordInput(record);

                            if constexpr (std::is_same<T, Medicine>::value)
                            {
                                preserveUpdateByIdFields(record, oldRecord);
                            }
                            else if constexpr (std::is_same<T, Customer>::value)
                            {
                                preserveUpdateByIdFields(record, oldRecord);
                            }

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
                        string name = readText("Enter Name to update: ");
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
                            readRecordInput(record);

                            for (int id : ids)
                            {
                                int offset;
                                if (fm.searchByID(id, offset, fileChar))
                                {
                                    file.clear();
                                    file.seekg(offset, ios::beg);

                                    T oldRecord;
                                    oldRecord.Read(file);

                                    T updatedRecord = record;
                                    if constexpr (std::is_same<T, Medicine>::value)
                                    {
                                        preserveUpdateByNameFields(updatedRecord, oldRecord);
                                    }
                                    else if constexpr (std::is_same<T, Customer>::value)
                                    {
                                        preserveUpdateByNameFields(updatedRecord, oldRecord);
                                    }

                                    fm.updateByID(id, updatedRecord, file, fileChar);
                                }
                            }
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
                if (title == "Medicine")
                {
                    currentVector = &medicinePrimaryIndex;
                }
                else if (title == "Customer")
                {
                    currentVector = &customerPrimaryIndex;
                }
                else
                {
                    currentVector = &salesPrimaryIndex;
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
                char mark;

                while (count < 5 && file.read(&mark, sizeof(char)))
                {
                    if (mark == '*')
                    {
                        int next = -1;
                        int recSize = 0;

                        if (!file.read((char *)&next, sizeof(int)) ||
                            !file.read((char *)&recSize, sizeof(int)))
                        {
                            break;
                        }

                        int consumed = (int)(sizeof(char) + sizeof(int) + sizeof(int));
                        if (recSize > consumed)
                        {
                            file.seekg(recSize - consumed, ios::cur);
                        }
                        continue;
                    }

                    file.seekg(-1, ios::cur);
                    T record;
                    record.Read(file);
                    record.display();
                    cout << "-----------------------\n";
                    count++;
                }

                condition = continueOperation();
            }
        }
    } while (choice != 0);
}

int main()
{
    loadAllIndexes();

    fstream medFile("data/medicine.dat", ios::in | ios::out | ios::binary);
    fstream custFile("data/customer.dat", ios::in | ios::out | ios::binary);
    fstream salesFile("data/sales.dat", ios::in | ios::out | ios::binary);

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

    if (!salesFile)
    {
        salesFile.clear();
        salesFile.open("data/sales.dat", ios::out | ios::binary);
        salesFile.write((char *)&header, sizeof(int));
        salesFile.close();
        salesFile.open("data/sales.dat", ios::in | ios::out | ios::binary);
    }

    FileManager<Medicine> FMed;
    FileManager<Customer> FCust;
    FileManager<Sales> FSales;

    int mChoice;

    do
    {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Administration\n";
        cout << "2. Sales Operations\n";
        cout << "0. Exit\n";

        mChoice = readMenuChoice("Choice: ", 0, 2);

        if (mChoice == 1)
        {
            int sub;

            do
            {
                cout << "\n--- Administration ---\n";
                cout << "1. Medicines\n";
                cout << "2. Customers\n";
                cout << "0. Back\n";

                sub = readMenuChoice("Choice: ", 0, 2);

                if (sub == 1)
                {
                    entityMenu<Medicine>(medFile, 'M', FMed);
                }
                else if (sub == 2)
                {
                    entityMenu<Customer>(custFile, 'C', FCust);
                }
            } while (sub != 0);
        }
        else if (mChoice == 2)
        {
            int sChoice;

            do
            {
                cout << "\n--- Sales Operations ---\n";
                cout << "1. Make a Sale\n";
                cout << "2. View Sale by ID\n";
                cout << "0. Back\n";

                sChoice = readMenuChoice("Choice: ", 0, 2);

                if (sChoice == 1)
                {
                    bool condition = true;

                    while (condition)
                    {
                        // 1. SEARCH MEDICINE BY NAME
                        string medName = readText("Enter Medicine Name: ");
                        vector<Medicine> medicines = searchMedicinesByName(medName, medFile, FMed);

                        if (medicines.empty())
                        {
                            cout << "Medicine not found.\n";
                            condition = tryAgain();
                            continue;
                        }

                        // Display medicines with ID, Name, Category, Price, Quantity
                        cout << "\nMatching medicines:\n";
                        cout << "ID\tName\t\tCategory\tPrice\tQuantity\n";
                        cout << "--------------------------------------------------\n";
                        for (const auto &med : medicines)
                        {
                            cout << med.getMedicineID() << "\t"
                                 << med.getMedicineName() << "\t\t"
                                 << med.getCategory() << "\t"
                                 << med.getPrice() << "\t"
                                 << med.getQuantity() << "\n";
                        }

                        int chosenMedID = chooseMedicineFromList(medicines);
                        if (chosenMedID == -1)
                        {
                            condition = tryAgain();
                            continue;
                        }

                        // 2. VALIDATE MEDICINE ID
                        int medOffset = GetOffset(chosenMedID, 'M');
                        if (medOffset == -1)
                        {
                            cout << "Medicine ID validation failed.\n";
                            condition = tryAgain();
                            continue;
                        }

                        medFile.clear();
                        medFile.seekg(medOffset, ios::beg);
                        Medicine selectedMed;
                        selectedMed.Read(medFile);

                        // 3. QUANTITY CHECK
                        int quantity;
                        while (true)
                        {
                            readInteger("Enter quantity: ", quantity);
                            if (quantity > 0 && quantity <= selectedMed.getQuantity())
                            {
                                break;
                            }
                            cout << "Invalid quantity. Available: " << selectedMed.getQuantity() << "\n";
                        }

                        // 4. CUSTOMER HANDLING
                        string custName = readText("Enter Customer Name: ");
                        vector<Customer> customers = searchCustomersByName(custName, custFile, FCust);

                        int chosenCustID;
                        Customer selectedCust;

                        if (customers.empty())
                        {
                            // Create new customer
                            int newCustID;
                            while (true)
                            {
                                readInteger("Customer not found. Enter new Customer ID: ", newCustID);
                                if (isIDUnique(newCustID, 'C', FMed, FCust, FSales))
                                {
                                    break;
                                }
                                cout << "ID already exists. Try again.\n";
                            }
                            selectedCust = createNewCustomer(newCustID, FCust, custFile);
                            FCust.insertRecord(selectedCust, custFile, 'C');
                            chosenCustID = newCustID;
                        }
                        else if (customers.size() == 1)
                        {
                            chosenCustID = customers[0].getCustomerID();
                            selectedCust = customers[0];
                        }
                        else
                        {
                            // Display customers with ID, Name, Phone
                            cout << "\nMatching customers:\n";
                            cout << "ID\tName\t\tPhone\n";
                            cout << "----------------------------\n";
                            for (const auto &cust : customers)
                            {
                                cout << cust.getCustomerID() << "\t"
                                     << cust.getCustomerName() << "\t\t"
                                     << cust.getPhone() << "\n";
                            }
                            chosenCustID = chooseCustomerFromList(customers);
                            // Find the selected customer
                            for (const auto &cust : customers)
                            {
                                if (cust.getCustomerID() == chosenCustID)
                                {
                                    selectedCust = cust;
                                    break;
                                }
                            }
                        }

                        // 5. CALCULATIONS
                        double unitPrice = selectedMed.getPrice();
                        double totalPrice = quantity * unitPrice;

                        // 6. UPDATE SYSTEM
                        // Update Medicine quantity
                        selectedMed.setQuantity(selectedMed.getQuantity() - quantity);
                        medFile.clear();
                        medFile.seekp(medOffset, ios::beg);
                        selectedMed.Write(medFile);

                        // Update Customer balance
                        int custOffset = GetOffset(chosenCustID, 'C');
                        if (custOffset != -1)
                        {
                            custFile.clear();
                            custFile.seekg(custOffset, ios::beg);
                            Customer tempCust;
                            tempCust.Read(custFile);
                            tempCust.setBalance(tempCust.getBalance() + totalPrice);
                            custFile.clear();
                            custFile.seekp(custOffset, ios::beg);
                            tempCust.Write(custFile);
                        }

                        // Create and insert Sales record
                        int saleID;
                        while (true)
                        {
                            readInteger("Enter Sale ID: ", saleID);
                            if (isIDUnique(saleID, 'S', FMed, FCust, FSales))
                            {
                                break;
                            }
                            cout << "Sale ID already exists. Try again.\n";
                        }

                        Sales sale;
                        sale.setSaleID(saleID);
                        sale.setMedicineID(chosenMedID);
                        sale.setMedicineName(selectedMed.getMedicineName());
                        sale.setCustomerName(selectedCust.getCustomerName());
                        sale.setQuantity(quantity);
                        sale.setUnitPrice(unitPrice);
                        sale.setTotalPrice(totalPrice);
                        sale.setSaleDate(getCurrentDate());

                        FSales.insertRecord(sale, salesFile, 'S');

                        // 9. OUTPUT
                        cout << "\nSale completed successfully!\n";
                        cout << "Medicine: " << selectedMed.getMedicineName() << "\n";
                        cout << "Quantity: " << quantity << "\n";
                        cout << "Total Price: $" << totalPrice << "\n";
                        cout << "Customer Balance: $" << (selectedCust.getBalance() + totalPrice) << "\n";

                        condition = continueOperation();
                    }
                }
                else if (sChoice == 2)
                {
                    bool condition = true;

                    while (condition)
                    {
                        int sid;
                        int offset;

                        readInteger("Enter Sale ID: ", sid);

                        if (FSales.searchByID(sid, offset, 'S'))
                        {
                            salesFile.clear();
                            salesFile.seekg(offset, ios::beg);

                            Sales s;
                            s.Read(salesFile);
                            s.display();

                            condition = continueOperation();
                        }
                        else
                        {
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
