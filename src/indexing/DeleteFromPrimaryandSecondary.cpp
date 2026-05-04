#include <iostream>
#include <vector>
#include "../../include/index.h"

using namespace std;

void DeleteFromPrimaryandSecondary(int id, char fileChar)
{
    switch(fileChar)
    {
        case 'C':
        {
            int low = 0, high = (int)customerPrimaryIndex.size() - 1;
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

            for(int i = 0; i < (int)customerSecondaryIndex.size(); i++)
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
            int low = 0, high = (int)medicinePrimaryIndex.size() - 1;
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

            for(int i = 0; i < (int)medicineSecondaryIndex.size(); i++)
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