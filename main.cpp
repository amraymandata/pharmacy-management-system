#include<iostream>
#include<string>
#include<fstream>
#include "include/pharmacy_system.h"
using namespace std;

int main(){
    fstream filemed("data/medicine.dat",ios::in|ios::out|ios::binary);
    fstream fileid("data/medicineNextId.dat",ios::in|ios::out|ios::binary);
    Medicine m,m2,m3;
    // insertMedicine(filemed,fileid);
    filemed.seekg(sizeof(Header),ios::beg);
    while(m.read(filemed))
    {   
        if(!m.isDeleted(filemed)){
        m.display();

    }
    }
}