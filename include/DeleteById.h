#include <iostream>
#include <fstream>
#include "fileManager.h"
using namespace std;
/*     الحته دي تقريبا المفروض من شغل احمد    */
struct Index
{
    int id;
    int offset;
};

Index indexArr[100];
int sizeArr;
/*  ahmed khaled   */

int GetOffset(int id)
{
    for (int i = 0; i < sizeArr; i++)
    {
        if (indexArr[i].id == id)
        {
            return indexArr[i].offset;
        }
    }
    return -1;
}
void SavePrimaryIndex()
{
    fstream file("primary.txt", ios::out | ios::binary);
    file.write((char *)&sizeArr, sizeof(sizeArr));
    for (int i = 0; i < sizeArr; i++)
    {
        file.write((char *)&indexArr[i], sizeof(Index));
    }

    file.close();
}
void DeleteFromPrimaryIndex(int id)
{
    int pos = -1;
    for (int i = 0; i < sizeArr; i++)
    {
        if (indexArr[i].id == id)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
        return;
    for (int i = pos; i < sizeArr - 1; i++)
    {
        indexArr[i] = indexArr[i + 1];
    }

    sizeArr--;

    SavePrimaryIndex();
}

/*    this funcion updites the primary file after deleation   */


void deleteByID(int ID, fstream &file)
{

    int offset = GetOffset(ID);

    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }

    int header;
    file.seekg(0, ios::beg);
    file.read((char *)&header, sizeof(header));

    int recSize = getRecordSize(file, offset);

    file.seekp(offset, ios::beg);

    char mark = '*';
    file.write(&mark, sizeof(mark));
    file.write((char *)&header, sizeof(header));   // link
    file.write((char *)&recSize, sizeof(recSize)); // size

    file.seekp(0, ios::beg);
    file.write((char *)&offset, sizeof(offset));

    DeleteFromPrimaryIndex(ID);
}
