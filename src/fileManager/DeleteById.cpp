#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;
// FIXED: removed wrong forward declaration 'int GetOffset(int id);' - already declared in index.h with correct signature
template <class T>
void FileManager<T>::deleteByID(int ID, fstream &file, char fileChar)
{
    int offset = GetOffset(ID, fileChar);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }

    string fileName;

    if (fileChar == 'M')
        fileName = "../../data/medicine.dat";
    else if (fileChar == 'C')
        fileName = "../../data/customer.dat";
    else if (fileChar == 'S')
        fileName = "../../data/sales.dat";
    else
    {
        cout << "Invalid file type\n";
        return;
    }

    int header;
    file.seekg(0, ios::beg);
    file.read((char *)&header, sizeof(header));

    int recSize = T::recordSize(fileName, offset);

    file.seekp(offset, ios::beg);

    char mark = '*';
    file.write(&mark, sizeof(mark));

    file.write((char *)&header, sizeof(header));

    file.write((char *)&recSize, sizeof(recSize));

    file.seekp(0, ios::beg);
    file.write((char *)&offset, sizeof(offset));

    DeleteFromPrimaryandSecondary(ID, fileChar);
}
