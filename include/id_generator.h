#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H
#include <string>
#include <fstream>
using namespace std;

void setFirstId(string filename);
int getNextMedicineID(fstream &file);
void updateNextMedicineID(int id, fstream &file);

#endif 