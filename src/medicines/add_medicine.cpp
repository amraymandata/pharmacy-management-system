#include <iostream>
#include <fstream>
#include "../../include/pharmacy_system.h"

using namespace std;

void searchMedicinebyid(fstream &filemed,int &recordoffset,int &recordsize,int id){
    //recordoffset = searchIndexbyID
    Medicine m;
    filemed.seekg(recordoffset,ios::beg);
    m.read(filemed);
    recordsize= m.recordSize();
    cout <<"DONE"<<endl;
}

void searchMedicinebyname(fstream &filemed,int &recordoffset,int &recordsize,const char name[]){
    //recordoffset = searchIndexbyiD
    Medicine m;
    filemed.seekg(recordoffset,ios::beg);
    m.read(filemed);
    recordsize= m.recordSize();
}

void insertMedicine(
fstream &filemed,
fstream &fileid
){
    Medicine m;
    m.setMedicineData(fileid);
    add_available(filemed,m);
}

void deleteMedicine(
fstream& file,
int recordOffset,
int recordSize
){
    int header=readHeader(file);

    DeletedNode deletedNode;

    deletedNode.nextOffset=header;
    deletedNode.size=recordSize;

    file.seekp(recordOffset,ios::beg);

    char mark='*';

    file.write(&mark,sizeof(char));

    file.write(
    (char*)&deletedNode,
    sizeof(DeletedNode)
    );

    writeHeader(
    file,
    recordOffset
    );

    cout<<"Deleted Successfully\n";
}
void updataMedicine(fstream& file,fstream &fileIdMedcine,int recordOffset)
{
    Medicine m;
    file.seekg(recordOffset,ios::beg);
    m.read(file);
    m.display();
    m.setMedicineData(file);

}