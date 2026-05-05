#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
template <class T>
bool FileManager<T>::searchByID(int id, int &offset , char fileChar)
{
    offset= GetOffset(id,fileChar);

    if(offset ==-1) {
        cerr << "DEBUG: Record with ID " << id << " not found in index\n";  // DEBUG
        return false;
    }
    
    cerr << "DEBUG: Found record with ID " << id << " at offset " << offset << endl;  // DEBUG

    return true;
    
}