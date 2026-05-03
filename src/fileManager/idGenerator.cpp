
#include "idGenerator.h"
#include <iostream>
#include <fstream>
#include "fileManager.h"
using namespace std;

int getNextID(fstream &file){
    int id ,nextID;
    file.seekg(sizeof(int), ios::beg);
    file.read((char*)&id, sizeof(id));
    int nextID = id + 1;
    file.seekp(sizeof(int), ios::beg);
    file.write((char*)&nextID, sizeof(nextID));
    return id;
}