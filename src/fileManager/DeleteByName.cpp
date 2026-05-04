#include <iostream>
#include <vector>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
// FIXED: removed global 'ids', now declared locally below
template <class T>
void FileManager<T>::deleteByName(char name[50], fstream &file , char fileChar)
{
    vector<int> ids; // FIXED: moved to local scope
    GetIDsByName(name, ids , fileChar);
    int count = ids.size();
    if (count == 0)
    {
        cout << " this name not found\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        deleteByID(ids[i], file,  fileChar); // FIXED: 'char' -> 'fileChar'
    }
}
