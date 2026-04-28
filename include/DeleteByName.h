#include <iostream>
#include <fstream>
#include "fileManager.h"
#include "DeleteById.h"
#include "SecondaryIndex.h"
using namespace std;

/*      هحتاج الدلة دي من تقريبا من احمد جالد
        الدالة دي المفروض ترجعلي
        array of id
*/
// int GetIDByName(string name) {}

void deleteAllByName(string name, fstream &file)
{

    int lengthOfarr; // وده الطول المبدأي بتاعه
    int arr[100];    //     ده ارريه مبدأ لحد ما احمد يعمل الفنكشن
    if (lengthOfarr == 0)
    {
        cout << "Name not found\n";
        return;
    }
    for (int i = 0; i < lengthOfarr; i++)
    {
        deleteByID(arr[i], file);
    }
    SaveSecondaryIndex();
}

/*    this funcion updites the secondary file after deleation   */

void SaveSecondaryIndex()
{

    fstream file("secondary.txt", ios::out | ios::binary);

    file.write((char *)&secSize, sizeof(secSize));
    for (int i = 0; i < secSize; i++)
    {
        file.write((char *)&secIndexArr[i], sizeof(SecIndex));
    }

    file.close();
}