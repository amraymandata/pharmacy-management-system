#ifndef FILEMANGER_H
#define FILEMANGER_H
#include <fstream>
using namespace std;
template <class T>
class FileManager
{
public:
    void deleteByID(int id, fstream &file);
    void deleteByName(string name, fstream &file);
    void updateByID(int id, const T &newObj, fstream &file);
    void updateByName(string name, const T &newObj, fstream &file);
    void insertRecord(const T &record, fstream &file);
    int getRecordSize(fstream &file, int offset);
    bool searchByID(int id, int &offset) ;
    bool searchByName(string name , int ids[] );
};

#endif