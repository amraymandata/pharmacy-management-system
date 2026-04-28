#include <fstream>
using namespace std;
    void deleteByID(int id, fstream& file);     
    void deleteByName(string name, fstream& file);
    void updateByID(int id, fstream& file);
    void updateByName(string name, fstream& file);
    template<class T>
    void insertRecord(const T& record, fstream& file);
    int getRecordSize(fstream &file, int offset);

