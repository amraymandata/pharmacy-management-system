#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
int GetOffset(int id); //  دي المفروض انا مستنيها من احمد خالد ... انا عملتلها  تعريف بس
template <class T>
void WriteRecord(fstream &file, int offset, const T &newObj); // دي المفروض انا مستنيها من احمد ... انا عملتلها  تعريف بس
template <class T>
void AddRecord(const T &newObj, fstream &file);  //دي المفروض انا مستنيها من عمرو خالد ... انا عملتلها  تعريف بس 
int GetRecordSize(fstream &file, int offset); // دي المفروض انا مستنيها من عمرو خالد ... انا عملتلها  تعريف بس
template <class T>
int GetObjectSize(T obj); // دي المفروض انا مستنيها من عمرو خالد ... انا عملتلها  تعريف بس
template <class T>
void FileManager<T>::updateByID(int id, const T &newObj, fstream &file)
{
    int offset = GetOffset(id);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }

    int oldSize = GetRecordSize(file, offset);
    int newSize = GetObjectSize(newObj);

    if (newSize <= oldSize)
    {
        WriteRecord(file, offset, newObj);
    }
    else
    {
        deleteByID(id, file);
        AddRecord(newObj, file);
    }
}