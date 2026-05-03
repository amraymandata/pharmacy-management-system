#include <iostream>
#include <vector>
#include "../../include/index.h"

using namespace std;

void DeleteByID(int id, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            
            for(int i = 0; i < salesPrimaryIndex.size(); i++)
            {
                if(salesPrimaryIndex[i].id == id)
                {
                    salesPrimaryIndex.erase(salesPrimaryIndex.begin() + i);
                    break;
                }
            }
            for(int i = 0; i < salesSecondaryIndex.size(); i++)
            {
                if(salesSecondaryIndex[i].id == id)
                {
                    salesSecondaryIndex.erase(salesSecondaryIndex.begin() + i);
                    break;
                }
            }
        } break;

        case 'C':
        {
            for(int i = 0; i < customerPrimaryIndex.size(); i++)
            {
                if(customerPrimaryIndex[i].id == id)
                {
                    customerPrimaryIndex.erase(customerPrimaryIndex.begin() + i);
                    break;
                }
            }
            for(int i = 0; i < customerSecondaryIndex.size(); i++)
            {
                if(customerSecondaryIndex[i].id == id)
                {
                    customerSecondaryIndex.erase(customerSecondaryIndex.begin() + i);
                    break;
                }
            }
        } break;

        case 'M':
        {
            for(int i = 0; i < medicinePrimaryIndex.size(); i++)
            {
                if(medicinePrimaryIndex[i].id == id)
                {
                    medicinePrimaryIndex.erase(medicinePrimaryIndex.begin() + i);
                    break;
                }
            }
            for(int i = 0; i < medicineSecondaryIndex.size(); i++)
            {
                if(medicineSecondaryIndex[i].id == id)
                {
                    medicineSecondaryIndex.erase(medicineSecondaryIndex.begin() + i);
                    break;
                }
            }
        } break;

        default:
            cout << "error!\n";
            break;
    }
}