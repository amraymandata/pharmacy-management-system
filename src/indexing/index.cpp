#include "../../include/index.h"
#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

void saveAllIndexes() {
	
	ofstream outCustP("CustomerPrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : customerPrimaryIndex) outCustP.write((char*)&pi, sizeof(pi));
	outCustP.close();

	ofstream outCustS("CustomerSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : customerSecondaryIndex) outCustS.write((char*)&si, sizeof(si));
	outCustS.close();

	
	ofstream outSalesP("SalesPrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : salesPrimaryIndex) outSalesP.write((char*)&pi, sizeof(pi));
	outSalesP.close();

	ofstream outSalesS("SalesSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : salesSecondaryIndex) outSalesS.write((char*)&si, sizeof(si));
	outSalesS.close();

	ofstream outMedP("MedicinePrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : medicinePrimaryIndex) outMedP.write((char*)&pi, sizeof(pi));
	outMedP.close();

	ofstream outMedS("MedicineSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : medicineSecondaryIndex) outMedS.write((char*)&si, sizeof(si));
	outMedS.close();

	cout << "All are saved .\n";
}
void loadAllIndexes() {
	
	ifstream inCustP("CustomerPrimary.txt", ios::binary);
	PrimaryIndex pi;
	if (inCustP) while (inCustP.read((char*)&pi, sizeof(pi))) customerPrimaryIndex.push_back(pi);
	inCustP.close();

	ifstream inCustS("CustomerSecondary.txt", ios::binary);
	SecondaryIndex si;
	if (inCustS) while (inCustS.read((char*)&si, sizeof(si))) customerSecondaryIndex.push_back(si);
	inCustS.close();

	
	ifstream inSalesP("SalesPrimary.txt", ios::binary);
	if (inSalesP) while (inSalesP.read((char*)&pi, sizeof(pi))) salesPrimaryIndex.push_back(pi);
	inSalesP.close();

	ifstream inSalesS("SalesSecondary.txt", ios::binary);
	if (inSalesS) while (inSalesS.read((char*)&si, sizeof(si))) salesSecondaryIndex.push_back(si);
	inSalesS.close();

	
	ifstream inMedP("MedicinePrimary.txt", ios::binary);
	if (inMedP) while (inMedP.read((char*)&pi, sizeof(pi))) medicinePrimaryIndex.push_back(pi);
	inMedP.close();

	ifstream inMedS("MedicineSecondary.txt", ios::binary);
	if (inMedS) while (inMedS.read((char*)&si, sizeof(si))) medicineSecondaryIndex.push_back(si);
	inMedS.close();

	cout << "All are loaded.\n";
}