#ifndef FILE_HEADER_H
#define FILE_HEADER_H
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
struct Header{
    int offset;
    int size;
};
Header readHeader(fstream &file);
void writeHeader(fstream &file,Header h);
void  initializeFile(string filename);
#endif   