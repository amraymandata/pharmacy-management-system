#ifndef FILEMANGER_H
#define FILEMANGER_H
#include <fstream>
#include <vector> // FIXED: added missing <vector> include
#include <string> // FIXED: added missing <string> include
using namespace std;
template <class T>
class FileManager
{
public:
    void deleteByID(int id, fstream &file , char fileChar);
    void deleteByName(char name[50], fstream &file, char fileChar);
    void updateByID(int id, const T &newObj, fstream &file, char fileChar);
    void updateByName(char name[50], const T &newObj, fstream &file, char fileChar);
    void insertRecord(const T &record, fstream &file, char fileChar);
    int getRecordSize(fstream &file, int offset);
    bool searchByID(int id, int &offset , char fileChar) ;
    bool searchByName(char name[] , vector<int>&ids , char fileChar); // FIXED: added missing semicolon
};

#endif
