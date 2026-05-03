#include "../../include/index.h"


static void copyName(char destination[50], const char source[])
{
    strncpy(destination, source, 49);
    destination[49] = '\0';
}

static void addSecondary(vector<SecondaryIndex>& index, const char name[], int id)
{
    for (const auto& entry : index)
        if (entry.id == id && strcmp(entry.name, name) == 0)
            return;

    SecondaryIndex newEntry{};
    copyName(newEntry.name, name);
    newEntry.id = id;
    index.push_back(newEntry);
    sort(index.begin(), index.end());
}

void AddToSecondaryIndex(const char name[], int id, FileType fileType)
{
    switch(fileType)
    {
        case FileType::Sales:
        {
            addSecondary(salesSecondaryIndex, name, id);
        } break;

        case FileType::Customer:
        {
            addSecondary(customerSecondaryIndex, name, id);
        } break;

        case FileType::Medicine:
        {
            addSecondary(medicineSecondaryIndex, name, id);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}

void AddToSecondaryIndex(const string& name, int id, FileType fileType)
{
    AddToSecondaryIndex(name.c_str(), id, fileType);
}
