#include <iostream>
#include <fstream>
#include "../../include/pharmacy_system.h"
using namespace std;
void searchMedicinebyid(fstream &filemed ,int &recordoffset ,int &recordsize,int id){

};
void searchMedicinebyname(fstream &filemed ,int &recordoffset ,int &recordsize,char name[]){

};
void insertMedicine(fstream &filemed ,fstream &fileid){
    Medicine m;
    m.setMedicineData(fileid);
    add_available(filemed,m);
    
}
void deleteMedicine(fstream& file,int recordOffset,int recordSize)
{
    Header head=readHeader(file);

    Header deletedNode;
    
    deletedNode.offset=head.offset;
    
    deletedNode.size=recordSize;
    
    file.seekp(recordOffset,ios::beg );
    
    char mark='*';
    
    file.write(&mark,1);
    
    file.write((char*)&deletedNode,sizeof(Header));
    
    head.offset=recordOffset;
    
    head.size=recordSize;
    
    writeHeader(file,head);
    cout<<"Deleted Successfully\n";
}