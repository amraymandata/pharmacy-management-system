#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

struct Customer {
	int id;
	char name[30];
	char address[50];
};


struct Sales {
	int salesId;
	int customerId;
	float amount;
};

 
struct Medicine {
	int medicineId;
	char name[30];
	float price;
};


vector<PrimaryIndex> customerPrimaryIndex;
vector<SecondaryIndex> customerSecondaryIndex;

vector<PrimaryIndex> salesPrimaryIndex;
vector<SecondaryIndex> salesSecondaryIndex;


vector<PrimaryIndex> medicinePrimaryIndex;
vector<SecondaryIndex> medicineSecondaryIndex;

struct PrimaryIndex {
	int id , offset;
	
	bool operator <(const PrimaryIndex& pi){
		return id < pi.id;
	}
};



struct SecondaryIndex {
	char name[14];
	int id; 


	bool operator <(const SecondaryIndex& si){
		if (strcmp(name, si.name) == 0)
			return id < si.id;
		return strcmp(name, si.name) < 0;
	}
};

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

void addNewCustomer(fstream& ioFile, Customer& c) {
	ioFile.seekp(0, ios::end);
	int offset = (int)ioFile.tellp();

	
	PrimaryIndex pi = { c.id, offset };
	customerPrimaryIndex.push_back(pi);
	sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end());


	SecondaryIndex si;
	strcpy(si.name, c.name);
	si.id = c.id;
	customerSecondaryIndex.push_back(si);
	sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end());

	ioFile.write((char*)&c, sizeof(c));
}


int searchCustomerById(int id , ) {
	int low = 0, high = customerPrimaryIndex.size() - 1;
	while (low <= high) {
		int mid = (low + high) / 2;
		if (customerPrimaryIndex[mid].id == id) return customerPrimaryIndex[mid].offset;
		if (customerPrimaryIndex[mid].id < id) low = mid + 1;
		else high = mid - 1;
	}
	return -1;
}


void searchCustomerByName(fstream& ioFile void addNewCustomer(fstream& ioFile, Customer& c)) {
	ioFile.seekp(0, ios::end);
	int offset = (int)ioFile.tellp();

	PrimaryIndex pi = { c.id, offset };
	customerPrimaryIndex.push_back(pi);
	sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end());

	
	SecondaryIndex si;
	strcpy(si.name, c.name);
	si.id = c.id;
	customerSecondaryIndex.push_back(si);
	sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end());

	ioFile.write((char*)&c, sizeof(c));
}

int searchCustomerById(int id) {
	int low = 0, high = customerPrimaryIndex.size() - 1;
	while (low <= high) {
		int mid = (low + high) / 2;
		if (customerPrimaryIndex[mid].id == id) return customerPrimaryIndex[mid].offset;
		if (customerPrimaryIndex[mid].id < id) low = mid + 1;
		else high = mid - 1;
	}
	return -1;
}


void searchCustomerByName(fstream& ioFile, char name[]) {
	bool found = false;
	for (auto& si : customerSecondaryIndex) {
		if (strcmp(si.name, name) == 0) {
			int offset = searchCustomerById(si.id); 
			if (offset != -1) {
				Customer c;
				ioFile.seekg(offset);
				ioFile.read((char*)&c, sizeof(c));
				cout << "Customer Found: " << c.name << " | ID: " << c.id << endl;
				found = true;
			}
		}
	}
	if (!found) cout << "Customer not found!\n";
}void addNewCustomer(fstream& ioFile, Customer& c) {
	ioFile.seekp(0, ios::end);
	int offset = (int)ioFile.tellp();

	
	PrimaryIndex pi = { c.id, offset };
	customerPrimaryIndex.push_back(pi);
	sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end());

	
	SecondaryIndex si;
	strcpy(si.name, c.name);
	si.id = c.id;
	customerSecondaryIndex.push_back(si);
	sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end());

	ioFile.write((char*)&c, sizeof(c));
}


int searchCustomerById(int id) {
	int low = 0, high = customerPrimaryIndex.size() - 1;
	while (low <= high) {
		int mid = (low + high) / 2;
		if (customerPrimaryIndex[mid].id == id) return customerPrimaryIndex[mid].offset;
		if (customerPrimaryIndex[mid].id < id) low = mid + 1;
		else high = mid - 1;
	}
	return -1;
}


void searchCustomerByName(fstream& ioFile, char name[]) {
	bool found = false;
	for (auto& si : customerSecondaryIndex) {
		if (si.name==name) {
			int offset = searchCustomerById(si.id); 
			if (offset != -1) {
				Customer c;
				ioFile.seekg(offset);
				ioFile.read((char*)&c, sizeof(c));
				cout << "Customer Found: " << c.name << " | ID: " << c.id << endl;
				found = true;
			}
		}
	}
	if (!found) cout << "Customer not found!\n";
}) {
	bool found = false;
	for (auto& si : customerSecondaryIndex) {
		if (strcmp(si.name, name) == 0) {
			int offset = searchCustomerById(si.id); // نستخدم الـ ID لنجيب الـ offset
			if (offset != -1) {
				Customer c;
				ioFile.seekg(offset);
				ioFile.read((char*)&c, sizeof(c));
				cout << "Customer Found: " << c.name << " | ID: " << c.id << endl;
				found = true;
			}
		}
	}
	if (!found) cout << "Customer not found!\n";
}
void addNewMedicine(fstream& ioFile, Medicine& m) {
	ioFile.seekp(0, ios::end);
	int offset = (int)ioFile.tellp();

	medicinePrimaryIndex.push_back({ m.medicineId, offset });
	sort(medicinePrimaryIndex.begin(), medicinePrimaryIndex.end());

	SecondaryIndex si;
	strcpy(si.name, m.name);
	si.id = m.medicineId;
	medicineSecondaryIndex.push_back(si);
	sort(medicineSecondaryIndex.begin(), medicineSecondaryIndex.end());

	ioFile.write((char*)&m, sizeof(m));
}

void searchMedicineByName(fstream& ioFile, char name[]) {
	for (auto& si : medicineSecondaryIndex) {
		if (strcmp(si.name, name) == 0) {

			for (auto& pi : medicinePrimaryIndex) {
				if (pi.id == si.id) {
					Medicine m;
					ioFile.seekg(pi.offset);
					ioFile.read((char*)&m, sizeof(m));
					cout << "Medicine Found: " << m.name << " | Price: " << m.price << endl;
					return;
				}
			}
		}
	}
	cout << "Medicine not found!\n";
}