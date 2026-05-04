#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
int GetOffset(int id);
template <class T>
void FileManager<T>::deleteByID(int ID, fstream &file , char fileChar)
{

    int offset = GetOffset(ID);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }
    int header;
    file.seekg(0, ios::beg);
    if (!file.read((char *)&header, sizeof(header)))
    {
        cout << "Invalid file header\n";
        return;
    }

    int recSize = recordSize(file, offset);
    file.seekp(offset, ios::beg);

    char mark = '*';
    file.write(&mark, sizeof(mark));
    file.write((char *)&header, sizeof(header));   // link
    file.write((char *)&recSize, sizeof(recSize)); // size

    file.seekp(0, ios::beg);
    file.write((char *)&offset, sizeof(offset));

   index.DeleteFromPrimaryIndex(ID ,  fileChar  );
   index.DeleteFromSecondaryIndex(ID , fileChar) ;
}
