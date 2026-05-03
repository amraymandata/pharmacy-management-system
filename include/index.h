#ifndef INDEX_H
#define INDEX_H




#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

    void DeleteFromPrimaryIndex(int ID , char fileChar  );
    void DeleteFromSecondaryIndex(char name[] ,char fileChar) ;
	void GetIDsByName(char name[], vector<int>& ids, char fileChar);
	void AddToSecondaryIndex(char name[], int id, char fileChar);
	void AddToPrimaryIndex(int id, int offset, char fileChar);
	int GetOffset(int id, char fileChar);
	


struct PrimaryIndex {
	int id , offset;
	
	bool operator <(const PrimaryIndex& pi){
		return id < pi.id;
	}
};



struct SecondaryIndex {
	char name[50];
	int id; 


	bool operator <(const SecondaryIndex& si){
		if (strcmp(name, si.name) == 0)
			return id < si.id;
		return strcmp(name, si.name) < 0;
	}
};


vector<PrimaryIndex> customerPrimaryIndex;
vector<SecondaryIndex> customerSecondaryIndex;

vector<PrimaryIndex> salesPrimaryIndex;
vector<SecondaryIndex> salesSecondaryIndex;


vector<PrimaryIndex> medicinePrimaryIndex;
vector<SecondaryIndex> medicineSecondaryIndex;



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

	cout << "all are saved .\n";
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

	cout << "all are loaded.\n";
}

#endif INDEX_H
