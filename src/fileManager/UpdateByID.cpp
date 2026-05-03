#include <iostream>
#include <fstream>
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
    int oldSize = recordSize(file, offset);
    int newSize = newObj.recordSize();

    if (newSize <= oldSize)
    {
        file.seekp(offset, ios::beg);
        newObj.write(file);
    }
    else
    {
        deleteByID(id, file, fileChar);
        file.seekp(0, ios::end);
        newObj.write(file);
        offset = file.tellp();
        char  name[50] = record.getSecondaryKey();
        AddToPrimaryIndex(id, offset, fileChar);
        AddToSecondaryIndex(name, id, fileChar);
    }
}