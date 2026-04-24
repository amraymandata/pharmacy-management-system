#include <iostream>
#include <fstream>
#include "../../include/medicine.h"
using namespace std;
void insertMedicine(fstream &file){
    Medicine m;
    m.setMedicineData(file);
    add_available(file,m);
    
}