#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
template <class T>
bool FileManager<T>::searchByID(int id, int &offset, char fileChar)
{
    offset = GetOffset(id, fileChar);

    if (offset == -1) {
        return false;
    }

    return true;
}