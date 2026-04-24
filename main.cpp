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
    int targetId,offset,size,count =0;
    cout<<"TargetId: ";
    cin>>targetId;
    cout<<"================================before=======================\n";

    while(m.read(filemed))
    {   
        if(!m.isDeleted(filemed)){
        m.display();
        
           
    }
    if(count ==targetId){
        size = m.recordSize();

    }
    if(count == targetId-1){
        offset =filemed.tellg();
    }
     count++;
    }
    deleteMedicine(filemed,offset,size);

cout<<"================================after=======================\n";

    while(m.read(filemed))
    {   
        if(!m.isDeleted(filemed)){
        m.display();

    }
    }
}