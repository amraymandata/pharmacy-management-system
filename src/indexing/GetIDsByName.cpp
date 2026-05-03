#include "../../include/index.h"

static void findIDsByName(const vector<SecondaryIndex>& index, const char name[], vector<int>& ids)
{
    int low = 0;
    int high = static_cast<int>(index.size()) - 1;
    while(low <= high)
    {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(index[mid].name, name);
        if(cmp == 0)
        {
            int first = mid;
            while(first > 0 && strcmp(index[first - 1].name, name) == 0)
                --first;

            for (int i = first; i < static_cast<int>(index.size()) && strcmp(index[i].name, name) == 0; ++i)
                ids.push_back(index[i].id);
            return;
        }
        if(cmp < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
}

void GetIDsByName(const char name[], vector<int>& ids, FileType fileType)
{
    switch(fileType)
    {
        case FileType::Sales:
        {
            findIDsByName(salesSecondaryIndex, name, ids);
        } break;

        case FileType::Customer:
        {
            findIDsByName(customerSecondaryIndex, name, ids);
        } break;

        case FileType::Medicine:
        {
            findIDsByName(medicineSecondaryIndex, name, ids);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}

void GetIDsByName(const string& name, vector<int>& ids, FileType fileType)
{
    GetIDsByName(name.c_str(), ids, fileType);
}
