#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
int GetOffset(int id); //  دي المفروض انا مستنيها من احمد خالد ... انا عملتلها  تعريف بس
template <class T>
void FileManager<T>::updateByID(int id, const T &newObj, fstream &file)
{
    int offset = GetOffset(id);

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
        newObj.WriteRecord(file);
    }
    else
    {
        deleteByID(id, file);
        file.seekp(0, ios::end);
        newObj.WriteRecord(file);
    }
}