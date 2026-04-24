#include<iostream>
#include<string>
#include "include/medicine.h"
#include "include/id_generator.h"
#include "include/file_header.h"
using namespace std;

int main(){
string file1 ="medicine.dat";
string file2 ="medicineNextId.dat";
initializeFile(file1);
setFirstId(file2);
cout<<"hello"<<endl;
}