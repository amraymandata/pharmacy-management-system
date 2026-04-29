#include <iostream>
#include <fstream>
#include"../../include/pharmacySystem.h"
using namespace std;

/*      هحتاج الدلة دي من تقريبا من احمد جالد
        الدالة دي المفروض ترجعلي
        array of id
*/
 int GetIDsByName(string name , int ids[]);
template<class T>
void FileManager<T>:: deleteByName(string name, fstream &file)
{

     int ids[100];
    int count = GetIDsByName(name, ids);  
    if (count == 0)
    {
        cout << " this name not found\n";
        return;
    }
    for (int i = 0; i < count; i++)
    {
        deleteByID(ids[i], file);
    }
    // SaveSecondaryIndex();
}

/*    this funcion updites the secondary file after deleation   */
//     المفروض شغل احمد خالد

// void SaveSecondaryIndex()
// {

//     fstream file("secondary.txt", ios::out | ios::binary);

//     file.write((char *)&secSize, sizeof(secSize));
//     for (int i = 0; i < secSize; i++)
//     {
//         file.write((char *)&secIndexArr[i], sizeof(SecIndex));
//     }

//     file.close();
// }