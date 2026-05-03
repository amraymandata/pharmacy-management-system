#include "../../include/index.h"


void AddToSecondaryIndex(char name[], int id, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            salesSecondaryIndex.push_back(newEntry);
        } break;

        case 'C':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            customerSecondaryIndex.push_back(newEntry);
        } break;

        case 'M':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            medicineSecondaryIndex.push_back(newEntry);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}
