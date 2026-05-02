#include <iostream>
#include <vector>
#include <fstream>
#include "../../include/pharmacySystem.h"

using namespace std;

vector<int> ids;
void GetIDsByName(string name, vector<int> &ids);
template <class T>
void FileManager<T>::deleteByName(string name, fstream &file)
{
    GetIDsByName(name, ids);
    int count = ids.size();
    if (count == 0)
    {
        cout << " this name not found\n";
        return;
    }
    for (int i = 0; i < count; i++)
    {
        deleteByID(ids[i], file);
    }
    // ahmed khaled
    DeleteFromSecodndaryIndex(name);
}
