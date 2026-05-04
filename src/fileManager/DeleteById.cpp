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
        fileName = "data/medicine.dat";
    else if (fileChar == 'C')
        fileName = "data/customer.dat";
    else if (fileChar == 'S')
        fileName = "data/sales.dat";
    else
    {
        cout << "Invalid file type\n";
        return;
    }

    file.clear();
    file.seekg(0, ios::end);
    streampos fileEnd = file.tellg();
    if (fileEnd == streampos(-1) || offset < (int)sizeof(int) || static_cast<streamoff>(offset) >= fileEnd)
    {
        cout << "Invalid file offset\n";
        return;
    }

    int header = -1;
    file.clear();
    file.seekg(0, ios::beg);
    if (!file.read((char *)&header, sizeof(header)))
    {
        cout << "Invalid file header\n";
        return;
    }

    int recSize = T::recordSize(fileName, offset);
    if (recSize <= 0)
    {
        cout << "Invalid record size\n";
        return;
    }

    file.clear();
    file.seekp(offset, ios::beg);

    char mark = '*';
    file.write(&mark, sizeof(mark));

    file.write((char *)&header, sizeof(header));

    file.write((char *)&recSize, sizeof(recSize));

    file.seekp(0, ios::beg);
    file.write((char *)&offset, sizeof(offset));

    DeleteFromPrimaryandSecondary(ID, fileChar);
}
