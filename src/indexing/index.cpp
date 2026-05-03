#include "../../include/index.h"
#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
#include<filesystem>
using namespace std;

vector<PrimaryIndex> customerPrimaryIndex;
vector<SecondaryIndex> customerSecondaryIndex;

vector<PrimaryIndex> salesPrimaryIndex;
vector<SecondaryIndex> salesSecondaryIndex;

vector<PrimaryIndex> medicinePrimaryIndex;
vector<SecondaryIndex> medicineSecondaryIndex;

static const char* customerPrimaryPath = "data/CustomerPrimary.txt";
static const char* customerSecondaryPath = "data/CustomerSecondary.txt";
static const char* salesPrimaryPath = "data/SalesPrimary.txt";
static const char* salesSecondaryPath = "data/SalesSecondary.txt";
static const char* medicinePrimaryPath = "data/MedicinePrimary.txt";
static const char* medicineSecondaryPath = "data/MedicineSecondary.txt";

void saveAllIndexes() {
	filesystem::create_directories("data");
	
	ofstream outCustP(customerPrimaryPath, ios::binary | ios::trunc);
	for (auto& pi : customerPrimaryIndex) outCustP.write((char*)&pi, sizeof(pi));
	outCustP.close();

	ofstream outCustS(customerSecondaryPath, ios::binary | ios::trunc);
	for (auto& si : customerSecondaryIndex) outCustS.write((char*)&si, sizeof(si));
	outCustS.close();

	
	ofstream outSalesP(salesPrimaryPath, ios::binary | ios::trunc);
	for (auto& pi : salesPrimaryIndex) outSalesP.write((char*)&pi, sizeof(pi));
	outSalesP.close();

	ofstream outSalesS(salesSecondaryPath, ios::binary | ios::trunc);
	for (auto& si : salesSecondaryIndex) outSalesS.write((char*)&si, sizeof(si));
	outSalesS.close();

	ofstream outMedP(medicinePrimaryPath, ios::binary | ios::trunc);
	for (auto& pi : medicinePrimaryIndex) outMedP.write((char*)&pi, sizeof(pi));
	outMedP.close();

	ofstream outMedS(medicineSecondaryPath, ios::binary | ios::trunc);
	for (auto& si : medicineSecondaryIndex) outMedS.write((char*)&si, sizeof(si));
	outMedS.close();

	cout << "All are saved .\n";
}
void loadAllIndexes() {
	customerPrimaryIndex.clear();
	customerSecondaryIndex.clear();
	salesPrimaryIndex.clear();
	salesSecondaryIndex.clear();
	medicinePrimaryIndex.clear();
	medicineSecondaryIndex.clear();
	
	ifstream inCustP(customerPrimaryPath, ios::binary);
	PrimaryIndex pi;
	if (inCustP) while (inCustP.read((char*)&pi, sizeof(pi))) customerPrimaryIndex.push_back(pi);
	inCustP.close();

	ifstream inCustS(customerSecondaryPath, ios::binary);
	SecondaryIndex si;
	if (inCustS) while (inCustS.read((char*)&si, sizeof(si))) customerSecondaryIndex.push_back(si);
	inCustS.close();

	
	ifstream inSalesP(salesPrimaryPath, ios::binary);
	if (inSalesP) while (inSalesP.read((char*)&pi, sizeof(pi))) salesPrimaryIndex.push_back(pi);
	inSalesP.close();

	ifstream inSalesS(salesSecondaryPath, ios::binary);
	if (inSalesS) while (inSalesS.read((char*)&si, sizeof(si))) salesSecondaryIndex.push_back(si);
	inSalesS.close();

	
	ifstream inMedP(medicinePrimaryPath, ios::binary);
	if (inMedP) while (inMedP.read((char*)&pi, sizeof(pi))) medicinePrimaryIndex.push_back(pi);
	inMedP.close();

	ifstream inMedS(medicineSecondaryPath, ios::binary);
	if (inMedS) while (inMedS.read((char*)&si, sizeof(si))) medicineSecondaryIndex.push_back(si);
	inMedS.close();

	sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end());
	sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end());
	sort(salesPrimaryIndex.begin(), salesPrimaryIndex.end());
	sort(salesSecondaryIndex.begin(), salesSecondaryIndex.end());
	sort(medicinePrimaryIndex.begin(), medicinePrimaryIndex.end());
	sort(medicineSecondaryIndex.begin(), medicineSecondaryIndex.end());

	cout << "All are loaded.\n";
}
