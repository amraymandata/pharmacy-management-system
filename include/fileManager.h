#ifndef FILEMANGER_H
#define FILEMANGER_H
#include <fstream>
using namespace std;
template<class T>
class FileManager{
public:
    void deleteByID(int id, fstream& file);
    void deleteByName(string name, fstream& file);
    void updateByID(int id, fstream& file);
    void updateByName(string name, fstream& file);
    void insertRecord(const T& record, fstream& file);
    int getRecordSize(fstream &file, int offset);

};

#endif 