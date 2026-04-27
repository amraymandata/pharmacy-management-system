#include<iostream>
#include<string>
#include<fstream>
#include "include/pharmacy_system.h"
using namespace std;

int main() {

int header=-1,id=0;

ofstream med("data/medicine.dat",ios::binary);
med.write((char*)&header,sizeof(header));
med.write((char*)&id,sizeof(id));

ofstream sales("data/sales.dat",ios::binary);
sales.write((char*)&header,sizeof(header));
sales.write((char*)&id,sizeof(id));

ofstream customer("data/customer.dat",ios::binary);
customer.write((char*)&header,sizeof(header));
customer.write((char*)&id,sizeof(id));
med.close();
sales.close();
customer.close();
}
