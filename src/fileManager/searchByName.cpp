#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
template<class T> 
bool FileManager<T>:: searchByName(char name[] , vector<int> &ids , char fileChar) {
        
    GetIDsByName(name,ids,fileChar);
    if(ids.size()==0)
        return false;

    return true;
    
}