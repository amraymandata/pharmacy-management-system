#include <iostream>
#include <fstream>
#include "../../include/id_generator.h"
using namespace std;
int getNextMedicineID(string path){
    fstream file(path,ios::in| ios::binary);
    int id;
    file.read((char*)&id,sizeof(id));
    file.close();
    return id;
};

void updateNextMedicineID(int id,string path){
    fstream file(path,ios::out|ios::trunc |ios::binary);
    int nextID = id + 1 ;
    file.write((char*)&nextID,sizeof(nextID));
    file.close();

};