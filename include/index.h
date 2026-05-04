#ifndef INDEX_H
#define INDEX_H




#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

    void DeleteFromPrimaryandSecondary(int id, char fileChar);
    void DeleteFromSecondaryIndex(char name[] ,char fileChar) ;
	void GetIDsByName(char name[], vector<int>& ids, char fileChar);
	void AddToSecondaryIndex(char name[], int id, char fileChar);
	void AddToPrimaryIndex(int id, int offset, char fileChar);
	int GetOffset(int id, char fileChar);
	
bool checkflag=false; 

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



void saveAllIndexes();




void loadAllIndexes();

#endif INDEX_H
