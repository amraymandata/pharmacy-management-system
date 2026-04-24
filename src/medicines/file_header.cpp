#include <iostream>
#include <fstream>
#include "../../include/file_header.h"
using namespace std;

int readHeader(fstream &file){
    int h;
    file.seekg(0, ios::beg);
    file.read((char*)&h, sizeof(h));
    return h;
}

void writeHeader(fstream &file, int h){
    file.seekp(0, ios::beg);
    file.write((char*)&h, sizeof(h));
}

void initializeFile(string filename){
    fstream file("data/" + filename, ios::out | ios::binary | ios::trunc);
    int h;
    h = -1;
    file.seekp(0, ios::beg);
    file.write((char*)&h, sizeof(h));
    file.close();
}