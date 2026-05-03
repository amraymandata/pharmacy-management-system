#ifndef INDEX_H
#define INDEX_H




#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

enum class FileType {
	Medicine,
	Customer,
	Sales
};

    void DeleteFromPrimaryIndex(int id, FileType fileType);
    void DeleteFromSecondaryIndex(const char name[], FileType fileType);
    void DeleteFromSecondaryIndexByID(int id, FileType fileType);
	void GetIDsByName(const char name[], vector<int>& ids, FileType fileType);
	void GetIDsByName(const string& name, vector<int>& ids, FileType fileType);
	void AddToSecondaryIndex(const char name[], int id, FileType fileType);
	void AddToSecondaryIndex(const string& name, int id, FileType fileType);
	void AddToPrimaryIndex(int id, int offset, FileType fileType);
	int GetOffset(int id, FileType fileType);
	


struct PrimaryIndex {
	int id , offset;
	
	bool operator <(const PrimaryIndex& pi) const {
		return id < pi.id;
	}
};



struct SecondaryIndex {
	char name[50];
	int id; 


	bool operator <(const SecondaryIndex& si) const {
		if (strcmp(name, si.name) == 0)
			return id < si.id;
		return strcmp(name, si.name) < 0;
	}
};


extern vector<PrimaryIndex> customerPrimaryIndex;
extern vector<SecondaryIndex> customerSecondaryIndex;

extern vector<PrimaryIndex> salesPrimaryIndex;
extern vector<SecondaryIndex> salesSecondaryIndex;


extern vector<PrimaryIndex> medicinePrimaryIndex;
extern vector<SecondaryIndex> medicineSecondaryIndex;



void saveAllIndexes();




void loadAllIndexes();

#endif
