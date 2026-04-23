#include <iostream>
#include <fstream>
#include "../../include/file_header.h"
using namespace std;
Header readHeader(fstream &file){
    Header h;
    file.seekg(0,ios::beg);
    file.read((char*)&h,sizeof(h));
    file.close();
    return h;
} 
void writeHeader(fstream &file,Header h){
    file.seekp(0,ios::beg);
    file.write((char*)&h,sizeof(h));
    file.close();
}
void initializeFile(string filename){
    fstream file("../../data/"+filename,ios::out|ios::binary|ios::trunc);
    cout<<"fileheader"<<endl;
    Header h;
    h.offset = -1;
    h.size = 0;
    file.seekp(0,ios::beg);
    file.write((char*)&h,sizeof(h));
    file.close();

}