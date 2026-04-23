#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H
#include<string>
using namespace std;
void setFirstId(string filename);
int getNextMedicineID(string filename);

void updateNextMedicineID(int id,string filename);
#endif 