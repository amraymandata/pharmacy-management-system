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
vector<PrimaryIndex> medicinePrimaryIndex;
vector<SecondaryIndex> medicineSecondaryIndex;

void saveAllIndexes() {
	
	ofstream outCustP("data/CustomerPrimary.dat", ios::binary | ios::trunc);
	for (auto& pi : customerPrimaryIndex) outCustP.write((char*)&pi, sizeof(pi));
	outCustP.close();

	ofstream outCustS("data/CustomerSecondary.dat", ios::binary | ios::trunc);
	for (auto& si : customerSecondaryIndex) outCustS.write((char*)&si, sizeof(si));
	outCustS.close();

	ofstream outMedP("data/MedicinePrimary.dat", ios::binary | ios::trunc);
	for (auto& pi : medicinePrimaryIndex) outMedP.write((char*)&pi, sizeof(pi));
	outMedP.close();

	ofstream outMedS("data/MedicineSecondary.dat", ios::binary | ios::trunc);
	for (auto& si : medicineSecondaryIndex) outMedS.write((char*)&si, sizeof(si));
	outMedS.close();

	cout << "All are saved .\n";
}

void loadAllIndexes() {
	customerPrimaryIndex.clear();
	customerSecondaryIndex.clear();
	medicinePrimaryIndex.clear();
	medicineSecondaryIndex.clear();

	streamoff customerFileSize = -1;
	streamoff medicineFileSize = -1;

	ifstream customerFile("data/customer.dat", ios::binary);
	if (customerFile)
	{
		customerFile.seekg(0, ios::end);
		streampos endPosition = customerFile.tellg();
		if (endPosition != streampos(-1)) customerFileSize = (streamoff)endPosition;
	}
	customerFile.close();

	ifstream medicineFile("data/medicine.dat", ios::binary);
	if (medicineFile)
	{
		medicineFile.seekg(0, ios::end);
		streampos endPosition = medicineFile.tellg();
		if (endPosition != streampos(-1)) medicineFileSize = (streamoff)endPosition;
	}
	medicineFile.close();

	ifstream inCustP("data/CustomerPrimary.dat", ios::binary);
	PrimaryIndex pi;
	if (inCustP) while (inCustP.read((char*)&pi, sizeof(pi)))
	{
		if (customerFileSize > (streamoff)sizeof(int) && pi.offset >= (int)sizeof(int) && (streamoff)pi.offset < customerFileSize)
			customerPrimaryIndex.push_back(pi);
	}
	inCustP.close();
	sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end());

	ifstream inCustS("data/CustomerSecondary.dat", ios::binary);
	SecondaryIndex si;
	if (inCustS) while (inCustS.read((char*)&si, sizeof(si)))
	{
		si.name[49] = '\0';
		if (GetOffset(si.id, 'C') != -1)
			customerSecondaryIndex.push_back(si);
	}
	inCustS.close();
	sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end());

	ifstream inMedP("data/MedicinePrimary.dat", ios::binary);
	if (inMedP) while (inMedP.read((char*)&pi, sizeof(pi)))
	{
		if (medicineFileSize > (streamoff)sizeof(int) && pi.offset >= (int)sizeof(int) && (streamoff)pi.offset < medicineFileSize)
			medicinePrimaryIndex.push_back(pi);
	}
	inMedP.close();
	sort(medicinePrimaryIndex.begin(), medicinePrimaryIndex.end());

	ifstream inMedS("data/MedicineSecondary.dat", ios::binary);
	if (inMedS) while (inMedS.read((char*)&si, sizeof(si)))
	{
		si.name[49] = '\0';
		if (GetOffset(si.id, 'M') != -1)
			medicineSecondaryIndex.push_back(si);
	}
	inMedS.close();
	sort(medicineSecondaryIndex.begin(), medicineSecondaryIndex.end());

	cout << "All are loaded.\n";
}