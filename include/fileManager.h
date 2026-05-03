#ifndef FILEMANGER_H
#define FILEMANGER_H
#include <fstream>
using namespace std;
template <class T>
class FileManager
{
public:
    void deleteByID(int id, fstream &file , char fileChar);
    void deleteByName(string name, fstream &file, char fileChar);
    void updateByID(int id, const T &newObj, fstream &file, char fileChar);
    void updateByName(string name, const T &newObj, fstream &file, char fileChar);
    void insertRecord(const T &record, fstream &file, char fileChar);
    int getRecordSize(fstream &file, int offset);
    bool searchByID(int id, int &offset , char fileChar) ;
    bool searchByName(string name , int ids[] , char fileChar );
};

#endif
