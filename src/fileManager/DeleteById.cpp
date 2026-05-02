#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"
#include "F:\file org\pharmacy-management-system\file.cpp"
using namespace std;
int GetOffset(int id);
void SavePrimaryIndex()
{
    //      ده المفروض شغل احمد

    // fstream file("primary.txt", ios::out | ios::binary);
    // file.write((char *)&sizeArr, sizeof(sizeArr));
    // for (int i = 0; i < sizeArr; i++)
    // {
    //     file.write((char *)&indexArr[i], sizeof(Index));
    // }
    // file.close();
}

void DeleteFromPrimaryIndex(int id)
{

    /*   انا هنا شغال كأنه هيعمل لود ف ارييه*/
    //      ده المفروض شغل احمد
    /* int pos = -1;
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



     */
}

/*    this funcion updites the primary file after deleation   */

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
    file.read((char *)&header, sizeof(header));

    int recSize = recordSize(file, offset);
    file.seekp(offset, ios::beg);

    char mark = '*';
    file.write(&mark, sizeof(mark));
    file.write((char *)&header, sizeof(header));   // link
    file.write((char *)&recSize, sizeof(recSize)); // size

    file.seekp(0, ios::beg);
    file.write((char *)&offset, sizeof(offset));

    DeleteFromPrimaryIndex(ID ,  fileChar  );
    
}
