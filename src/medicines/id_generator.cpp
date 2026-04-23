#include <iostream>
#include <fstream>
#include "../../include/id_generator.h"
using namespace std;
void setFirstId(string filename){
    fstream file("../../data/"+filename,ios::out|ios::trunc |ios::binary);
    cout <<"id_genertor"<<endl;
    int id = 0;
    file.seekp(0,ios::beg);
    file.write((char*)&id,sizeof(id));
    file.close();
    
}
int getNextMedicineID(string filename){
    fstream file("../../data/"+filename,ios::in| ios::binary);
    int id;
    file.seekg(0,ios::beg);
    file.read((char*)&id,sizeof(id));
    file.close();
    return id;
};

void updateNextMedicineID(int id,string filename){
    fstream file("../../data/"+filename,ios::out|ios::trunc |ios::binary);
    int nextID = id + 1 ;
    file.seekp(0,ios::beg);
    file.write((char*)&nextID,sizeof(nextID));
    file.close();

};