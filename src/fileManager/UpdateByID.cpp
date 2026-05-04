#include <iostream>
#include <fstream>
#include <cstring> // FIXED: added for strncpy
#include "../../include/pharmacySystem.h"
using namespace std;
template <class T>
void FileManager<T>::updateByID(int id, const T &newObj, fstream &file, char fileChar)
{
    int offset = GetOffset(id, fileChar);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }
    // FIXED: match DeleteById.cpp pattern - determine fileName from fileChar
    string fileName;
    if (fileChar == 'M') fileName = "../../data/medicine.dat";
    else if (fileChar == 'C') fileName = "../../data/customer.dat";
    else if (fileChar == 'S') fileName = "../../data/sales.dat";

    int oldSize = T::recordSize(fileName, offset); // FIXED: was getRecordSize (removed)
    int newSize = const_cast<T&>(newObj).recordSize(); // FIXED: const_cast

    if (newSize <= oldSize)
    {
        file.seekp(offset, ios::beg);
        const_cast<T&>(newObj).Write((ofstream&)file); // FIXED: write -> Write, const_cast
    }
    else
    {
        deleteByID(id, file, fileChar);
        file.seekp(0, ios::end);
        const_cast<T&>(newObj).Write((ofstream&)file); // FIXED: write -> Write, const_cast
        offset = (int)file.tellp();
        string nameStr = const_cast<T&>(newObj).getSecondaryKey(); // FIXED: record -> newObj, proper type
        char  name[50]; // FIXED: proper char array
        strncpy(name, nameStr.c_str(), 49); // FIXED
        name[49] = '\0'; // FIXED
        AddToPrimaryIndex(id, offset, fileChar);
        AddToSecondaryIndex(name, id, fileChar);
    }
}