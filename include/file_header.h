#ifndef FILE_HEADER_H
#define FILE_HEADER_H
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
/*
Reads the header from the beginning of the file
and returns the top offset of the Avail List.
*/
int readHeader(fstream &file);
/*
Updates/writes a new header value
(top deleted record offset) at the beginning
of the file.
*/
void writeHeader(fstream &file,int h);
/*
Creates a new file and initializes its header
with -1 to indicate an empty Avail List.
*/
void  initializeFile(string filename);
#endif   