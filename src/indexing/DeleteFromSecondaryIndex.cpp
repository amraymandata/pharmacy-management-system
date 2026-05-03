#include "../../include/index.h"

static void deleteSecondaryByName(vector<SecondaryIndex>& index, const char name[])
{
    index.erase(
        remove_if(index.begin(), index.end(), [name](const SecondaryIndex& entry) {
            return strcmp(entry.name, name) == 0;
        }),
        index.end());
}

static void deleteSecondaryByID(vector<SecondaryIndex>& index, int id)
{
    index.erase(
        remove_if(index.begin(), index.end(), [id](const SecondaryIndex& entry) {
            return entry.id == id;
        }),
        index.end());
}

void DeleteFromSecondaryIndex(const char name[], FileType fileType)
{
    switch(fileType)
    {
        case FileType::Sales:
        {
            deleteSecondaryByName(salesSecondaryIndex, name);
        } break;

        case FileType::Customer:
        {
            deleteSecondaryByName(customerSecondaryIndex, name);
        } break;

        case FileType::Medicine:
        {
            deleteSecondaryByName(medicineSecondaryIndex, name);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}

void DeleteFromSecondaryIndexByID(int id, FileType fileType)
{
    switch(fileType)
    {
        case FileType::Sales:
            deleteSecondaryByID(salesSecondaryIndex, id);
            break;
        case FileType::Customer:
            deleteSecondaryByID(customerSecondaryIndex, id);
            break;
        case FileType::Medicine:
            deleteSecondaryByID(medicineSecondaryIndex, id);
            break;
        default:
            cout << "error!\n";
            break;
    }
}
