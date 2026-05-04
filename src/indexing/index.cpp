#include "../../include/index.h"
#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

// FIXED: actual definitions of extern global vectors declared in index.h
vector<PrimaryIndex> customerPrimaryIndex;
vector<SecondaryIndex> customerSecondaryIndex;
vector<PrimaryIndex> salesPrimaryIndex;
vector<SecondaryIndex> salesSecondaryIndex;
vector<PrimaryIndex> medicinePrimaryIndex;
vector<SecondaryIndex> medicineSecondaryIndex;

void saveAllIndexes() {
	
	ofstream outCustP("../../data/CustomerPrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : customerPrimaryIndex) outCustP.write((char*)&pi, sizeof(pi));
	outCustP.close();

	ofstream outCustS("../../data/CustomerSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : customerSecondaryIndex) outCustS.write((char*)&si, sizeof(si));
	outCustS.close();

	
	ofstream outSalesP("../../data/SalesPrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : salesPrimaryIndex) outSalesP.write((char*)&pi, sizeof(pi));
	outSalesP.close();

	ofstream outSalesS("../../data/SalesSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : salesSecondaryIndex) outSalesS.write((char*)&si, sizeof(si));
	outSalesS.close();

	ofstream outMedP("../../data/MedicinePrimary.txt", ios::binary | ios::trunc);
	for (auto& pi : medicinePrimaryIndex) outMedP.write((char*)&pi, sizeof(pi));
	outMedP.close();

	ofstream outMedS("../../data/MedicineSecondary.txt", ios::binary | ios::trunc);
	for (auto& si : medicineSecondaryIndex) outMedS.write((char*)&si, sizeof(si));
	outMedS.close();

	cout << "All are saved .\n";
}
void loadAllIndexes() {
	
	ifstream inCustP("../../data/CustomerPrimary.dat", ios::binary); // FIXED: broken string literal
	PrimaryIndex pi;
	if (inCustP) while (inCustP.read((char*)&pi, sizeof(pi))) customerPrimaryIndex.push_back(pi);
	inCustP.close();

	ifstream inCustS("../../data/CustomerSecondary.dat", ios::binary); // FIXED: broken string literal
	SecondaryIndex si;
	if (inCustS) while (inCustS.read((char*)&si, sizeof(si))) customerSecondaryIndex.push_back(si);
	inCustS.close();

	
	ifstream inSalesP("../../data/SalesPrimary.dat", ios::binary); // FIXED: broken string literal
	if (inSalesP) while (inSalesP.read((char*)&pi, sizeof(pi))) salesPrimaryIndex.push_back(pi);
	inSalesP.close();

	ifstream inSalesS("../../data/SalesSecondary.dat", ios::binary); // FIXED: broken string literal
	if (inSalesS) while (inSalesS.read((char*)&si, sizeof(si))) salesSecondaryIndex.push_back(si);
	inSalesS.close();

	
	ifstream inMedP("../../data/MedicinePrimary.dat", ios::binary); // FIXED: broken string literal
	if (inMedP) while (inMedP.read((char*)&pi, sizeof(pi))) medicinePrimaryIndex.push_back(pi);
	inMedP.close();

	ifstream inMedS("../../data/MedicineSecondary.dat", ios::binary); // FIXED: broken string literal
	if (inMedS) while (inMedS.read((char*)&si, sizeof(si))) medicineSecondaryIndex.push_back(si);
	inMedS.close();

	cout << "All are loaded.\n";
}