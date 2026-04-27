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

int getNextID(fstream &file){
    int id ,nextID;
    file.seekg(sizeof(int), ios::beg);
    file.read((char*)&id, sizeof(id));
    int nextID = id + 1;
    file.seekp(sizeof(int), ios::beg);
    file.write((char*)&nextID, sizeof(nextID));
    return id;
}

