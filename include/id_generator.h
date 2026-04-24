#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H
#include <string>
#include <fstream>
using namespace std;
/*
Initializes the ID file with the first available
medicine ID if the file is empty/new.
*/
void setFirstId(string filename);
/*
Reads and returns the next available medicine ID
from the ID file.
*/
int getNextMedicineID(fstream &file);
/*
Updates the stored next available medicine ID
after inserting a new medicine record.
*/
void updateNextMedicineID(int id, fstream &file);

#endif 