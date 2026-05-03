#include "../../include/index.h"

void DeleteByName(char name[], char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            for(int i = 0; i < salesSecondaryIndex.size(); i++)
            {
                if(strcmp(salesSecondaryIndex[i].name, name) == 0)
                {
                    int id = salesSecondaryIndex[i].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    salesSecondaryIndex.erase(salesSecondaryIndex.begin() + i);
                    i--;
                }
            }
        } break;

        case 'C':
        {
            for(int i = 0; i < customerSecondaryIndex.size(); i++)
            {
                if(strcmp(customerSecondaryIndex[i].name, name) == 0)
                {
                    int id = customerSecondaryIndex[i].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    customerSecondaryIndex.erase(customerSecondaryIndex.begin() + i);
                    i--;
                }
            }
        } break;

        case 'M':
        {
            for(int i = 0; i < medicineSecondaryIndex.size(); i++)
            {
                if(strcmp(medicineSecondaryIndex[i].name, name) == 0)
                {
                    int id = medicineSecondaryIndex[i].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    medicineSecondaryIndex.erase(medicineSecondaryIndex.begin() + i);
                    i--;
                }
            }
        } break;

        default:
            cout << "error!\n";
            break;
    }
}
