#ifndef ADD_MEDICINE_H
#define ADD_MEDICINE_H
#include <fstream>
using namespace std;
void searchMedicinebyid(fstream &filemed ,int &recordoffset ,int &recordsize,int id);
void searchMedicinebyname(fstream &filemed ,int &recordoffset ,int &recordsize,char name[]);
void insertMedicine(fstream &filemed,fstream &fileid);
void deleteMedicine(fstream& filemed,int recordOffset,int recordSize);
void updataMedicine(fstream& filemed,fstream &fileIdMedcine,int recordOffset);

#endif