#include "../../include/index.h"

void GetIDsByName(char name[], vector<int>& ids, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            int low = 0, high = (int)salesSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(salesSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    ids.push_back(salesSecondaryIndex[mid].id);

                    // نروح لفوق لو فيه تكرار
                    int temp = mid - 1;
                    while(temp >= 0 && strcmp(salesSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(salesSecondaryIndex[temp].id);
                        temp--;
                    }

                    // نروح لتحت لو فيه تكرار
                    temp = mid + 1;
                    while(temp < (int)salesSecondaryIndex.size() && strcmp(salesSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(salesSecondaryIndex[temp].id);
                        temp++;
                    }
                    break;
                }
                else if(cmp < 0)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        case 'C':
        {
            int low = 0, high = (int)customerSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(customerSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    ids.push_back(customerSecondaryIndex[mid].id);

                    int temp = mid - 1;
                    while(temp >= 0 && strcmp(customerSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(customerSecondaryIndex[temp].id);
                        temp--;
                    }

                    temp = mid + 1;
                    while(temp < (int)customerSecondaryIndex.size() && strcmp(customerSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(customerSecondaryIndex[temp].id);
                        temp++;
                    }
                    break;
                }
                else if(cmp < 0)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        case 'M':
        {
            int low = 0, high = (int)medicineSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(medicineSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    ids.push_back(medicineSecondaryIndex[mid].id);

                    int temp = mid - 1;
                    while(temp >= 0 && strcmp(medicineSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(medicineSecondaryIndex[temp].id);
                        temp--;
                    }

                    temp = mid + 1;
                    while(temp < (int)medicineSecondaryIndex.size() && strcmp(medicineSecondaryIndex[temp].name, name) == 0)
                    {
                        ids.push_back(medicineSecondaryIndex[temp].id);
                        temp++;
                    }
                    break;
                }
                else if(cmp < 0)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        default:
            cout << "error!\n";
            break;
    }
}
