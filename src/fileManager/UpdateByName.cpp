#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
int GetIDsByName(const char name[], int ids[]);      
template <class T>
void FileManager<T>::updateByName(string name, const T &newObj, fstream &file)
{
    int ids[100];
    int count = GetIDsByName(name.c_str(), ids);

    if (count == 0)
    {
        cout << " this name not found\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        updateByID(ids[i], newObj, file);
    }
}
