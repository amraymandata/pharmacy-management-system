#include <iostream>
#include <fstream>
#include "../../include/id_generator.h"
using namespace std;

void setFirstId(string filename){
    fstream file("data/" + filename, ios::out | ios::binary | ios::trunc);
    int id = 0;
    file.seekp(0, ios::beg);
    file.write((char*)&id, sizeof(id));
    file.close();
}

int getNextMedicineID(fstream &file){
    int id;
    file.seekg(0, ios::beg);
    file.read((char*)&id, sizeof(id));
    return id;
}

void updateNextMedicineID(int id, fstream &file){
    int nextID = id + 1;
    file.seekp(0, ios::beg);
    file.write((char*)&nextID, sizeof(nextID));
}