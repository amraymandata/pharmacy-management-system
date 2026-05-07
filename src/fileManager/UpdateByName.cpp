#include <iostream>
#include <vector>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
template <class T>
void FileManager<T>::updateByName(char name[50], const T &newObj, fstream &file, char fileChar)
{
    vector<int> ids;
    GetIDsByName(name, ids, fileChar);
    int count = ids.size();
    updateByID(ids[0], newObj, file, fileChar);
}
