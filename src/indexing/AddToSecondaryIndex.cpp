#include "../../include/index.h"


void AddToSecondaryIndex(char name[], int id, char fileChar)
{
    checkflag=true;
    switch(fileChar)
    {
        case 'S':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            salesSecondaryIndex.push_back(newEntry);
            sort(salesSecondaryIndex.begin(), salesSecondaryIndex.end(), [](SecondaryIndex a, SecondaryIndex b) {
                return strcmp(a.name, b.name) < 0;
            });
        } break;

        case 'C':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            customerSecondaryIndex.push_back(newEntry);
            sort(customerSecondaryIndex.begin(), customerSecondaryIndex.end(), [](SecondaryIndex a, SecondaryIndex b) {
                return strcmp(a.name, b.name) < 0;
            });
        } break;

        case 'M':
        {
            SecondaryIndex newEntry;
            strcpy(newEntry.name, name);
            newEntry.id = id;
            medicineSecondaryIndex.push_back(newEntry);
            sort(medicineSecondaryIndex.begin(), medicineSecondaryIndex.end(), [](SecondaryIndex a, SecondaryIndex b) {
                return strcmp(a.name, b.name) < 0;
            });
        } break;

        default:
            cout << "error!\n";
            break;
    }
}
