#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
int GetOffset(int id); //  دي المفروض انا مستنيها من احمد خالد ... انا عملتلها  تعريف بس
template <class T>
void FileManager<T>::updateByID(int id, const T &newObj, fstream &file , char fileChar)
{
    int offset = GetOffset(id ,fileChar);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }
<<<<<<< HEAD
    // FIXED: match DeleteById.cpp pattern - determine fileName from fileChar
    string fileName;
    if (fileChar == 'M') fileName = "data/medicine.dat";
    else if (fileChar == 'C') fileName = "data/customer.dat";
    else if (fileChar == 'S') fileName = "data/sales.dat";
    else
    {
        cout << "Invalid file type\n";
        return;
    }

    int oldSize = T::recordSize(fileName, offset); // FIXED: was getRecordSize (removed)
    int newSize = const_cast<T&>(newObj).recordSize(); // FIXED: const_cast
    if (oldSize <= 0 || newSize <= 0)
    {
        cout << "Invalid record size\n";
        return;
    }
=======
    int oldSize = recordSize(file, offset);
    int newSize = newObj.recordSize();
>>>>>>> 2c76f4ff585464b7585939be7d48e0a1518ea400

    if (newSize <= oldSize)
    {
        file.clear();
        file.seekp(offset, ios::beg);
<<<<<<< HEAD
        const_cast<T&>(newObj).Write(file); // FIXED: write -> Write, const_cast

        string nameStr = const_cast<T&>(newObj).getSecondaryKey();
        char name[50];
        strncpy(name, nameStr.c_str(), 49);
        name[49] = '\0';

        DeleteFromPrimaryandSecondary(id, fileChar);
        AddToPrimaryIndex(id, offset, fileChar);
        AddToSecondaryIndex(name, id, fileChar);
    }
    else
    {
        deleteByID(id, file, fileChar);
        file.clear();
        file.seekp(0, ios::end);
        streampos offsetPosition = file.tellp();
        if (offsetPosition == streampos(-1))
        {
            cout << "Invalid file position\n";
            return;
        }

        // FIX: store the start offset before writing the updated record
        offset = (int)offsetPosition;
        const_cast<T&>(newObj).Write(file); // FIXED: write -> Write, const_cast
        string nameStr = const_cast<T&>(newObj).getSecondaryKey(); // FIXED: record -> newObj, proper type
        char  name[50]; // FIXED: proper char array
        strncpy(name, nameStr.c_str(), 49); // FIXED
        name[49] = '\0'; // FIXED
        AddToPrimaryIndex(id, offset, fileChar);
        AddToSecondaryIndex(name, id, fileChar);
=======
        newObj.WriteRecord(file);
    }
    else
    {
        deleteByID(id, file , fileChar);
        file.seekp(0, ios::end);
        newObj.WriteRecord(file);
>>>>>>> 2c76f4ff585464b7585939be7d48e0a1518ea400
    }
}
