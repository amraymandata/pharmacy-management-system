#include "../../include/index.h"

void DeleteByName(char name[], char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            int low = 0, high = salesSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(salesSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    // مسح الـ mid
                    int id = salesSecondaryIndex[mid].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    salesSecondaryIndex.erase(salesSecondaryIndex.begin() + mid);

                    // نفضل نمسح اللى قبله لو نفس الاسم
                    while(mid - 1 >= 0 && strcmp(salesSecondaryIndex[mid - 1].name, name) == 0)
                    {
                        mid--;
                        int id = salesSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        salesSecondaryIndex.erase(salesSecondaryIndex.begin() + mid);
                    }

                    // نفضل نمسح اللى بعده لو نفس الاسم
                    while(mid < salesSecondaryIndex.size() && strcmp(salesSecondaryIndex[mid].name, name) == 0)
                    {
                        int id = salesSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        salesSecondaryIndex.erase(salesSecondaryIndex.begin() + mid);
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
            int low = 0, high = customerSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(customerSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    int id = customerSecondaryIndex[mid].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    customerSecondaryIndex.erase(customerSecondaryIndex.begin() + mid);

                    while(mid - 1 >= 0 && strcmp(customerSecondaryIndex[mid - 1].name, name) == 0)
                    {
                        mid--;
                        int id = customerSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        customerSecondaryIndex.erase(customerSecondaryIndex.begin() + mid);
                    }

                    while(mid < customerSecondaryIndex.size() && strcmp(customerSecondaryIndex[mid].name, name) == 0)
                    {
                        int id = customerSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        customerSecondaryIndex.erase(customerSecondaryIndex.begin() + mid);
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
            int low = 0, high = medicineSecondaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                int cmp = strcmp(medicineSecondaryIndex[mid].name, name);
                if(cmp == 0)
                {
                    int id = medicineSecondaryIndex[mid].id;
                    DeleteFromPrimaryIndex(id, fileChar);
                    medicineSecondaryIndex.erase(medicineSecondaryIndex.begin() + mid);

                    while(mid - 1 >= 0 && strcmp(medicineSecondaryIndex[mid - 1].name, name) == 0)
                    {
                        mid--;
                        int id = medicineSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        medicineSecondaryIndex.erase(medicineSecondaryIndex.begin() + mid);
                    }

                    while(mid < medicineSecondaryIndex.size() && strcmp(medicineSecondaryIndex[mid].name, name) == 0)
                    {
                        int id = medicineSecondaryIndex[mid].id;
                        DeleteFromPrimaryIndex(id, fileChar);
                        medicineSecondaryIndex.erase(medicineSecondaryIndex.begin() + mid);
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
