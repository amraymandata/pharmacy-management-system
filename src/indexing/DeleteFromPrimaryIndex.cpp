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
            // binary search in primary by id
            int low = 0, high = salesPrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(salesPrimaryIndex[mid].id == id)
                {
                    salesPrimaryIndex.erase(salesPrimaryIndex.begin() + mid);
                    break;
                }
                else if(salesPrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
            }

            // linear search in secondary by id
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
            int low = 0, high = customerPrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(customerPrimaryIndex[mid].id == id)
                {
                    customerPrimaryIndex.erase(customerPrimaryIndex.begin() + mid);
                    break;
                }
                else if(customerPrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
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
            int low = 0, high = medicinePrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(medicinePrimaryIndex[mid].id == id)
                {
                    medicinePrimaryIndex.erase(medicinePrimaryIndex.begin() + mid);
                    break;
                }
                else if(medicinePrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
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