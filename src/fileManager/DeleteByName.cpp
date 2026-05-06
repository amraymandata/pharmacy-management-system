#include <iostream>
#include <vector>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
template <class T>
void FileManager<T>::deleteByName(char name[50], fstream &file, char fileChar)
{
    vector<int> ids;
    GetIDsByName(name, ids, fileChar);
    int count = ids.size();
    if (count == 0)
    {
        cout << "  [!] Name not found.\n";
        return;
    }
  
        deleteByID(ids[0], file, fileChar);
    
}
