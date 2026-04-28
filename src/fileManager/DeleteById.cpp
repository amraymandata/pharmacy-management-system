#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
using namespace std;

/*     الحته دي تقريبا المفروض من شغل احمد    */
struct Index {
    int id;
    int offset;
};

Index indexArr[100];
int sizeArr;
         /*   amr khaled  */
template<class T>
int FileManager<T>::getRecordSize(fstream &file, int offset)
{
    file.seekg(offset, ios::beg);

    int size = 0;
    char ch;

    while (file.get(ch))
    {
        size++;
        if (ch == '$')
            break;
    }

    return size;
}

      /*  ahmed khaled   */
int  getOffset(int id)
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
template<class T>
void FileManager<T>::deleteByID(int ID, fstream &file)
{

    int offset = getOffset(ID);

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

    // DeleteFromPrimaryIndex(ID);  //   created by me of by ahmed khaled 
}
