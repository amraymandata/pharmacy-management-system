#ifndef ADD_MEDICINE_H
#define ADD_MEDICINE_H

#include <fstream>
using namespace std;
void searchMedicine(fstream &filemed ,int &recordoffset ,int &recordsize);
void insertMedicine(fstream &filemed,fstream &fileid);
void deleteMedicine(fstream& file,int recordOffset,int recordSize
);
#endif