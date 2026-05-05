#include <iostream>
#include <fstream>
#include <cstring> // added for strncpy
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
    string fileName;
    if (fileChar == 'M')
        fileName = "data/medicine.dat";
    else if (fileChar == 'C')
        fileName = "data/customer.dat";
    else if (fileChar == 'S')
        fileName = "data/sales.dat";
    else
    {
        cout << "Invalid file type\n";
        return;
    }

    int oldSize = T::recordSize(fileName, offset);
    int newSize = const_cast<T &>(newObj).recordSize();
    if (oldSize <= 0 || newSize <= 0)
    {
        cout << "Invalid record size\n";
        return;
    }

    if (newSize <= oldSize)
    {
        file.clear();
        file.seekp(offset, ios::beg);
        const_cast<T &>(newObj).Write(file);

        string nameStr = const_cast<T &>(newObj).getSecondaryKey();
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

        offset = (int)offsetPosition;
        const_cast<T &>(newObj).Write(file);
        string nameStr = const_cast<T &>(newObj).getSecondaryKey();
        char name[50];
        strncpy(name, nameStr.c_str(), 49);
        name[49] = '\0';
        AddToPrimaryIndex(id, offset, fileChar);
        AddToSecondaryIndex(name, id, fileChar);
    }
}
