#include <iostream>
#include <vector>
#include "../../include/index.h"

using namespace std;

static void deletePrimary(vector<PrimaryIndex>& index, int id)
{
    auto it = lower_bound(index.begin(), index.end(), PrimaryIndex{id, 0});
    if (it != index.end() && it->id == id)
        index.erase(it);
}

void DeleteFromPrimaryIndex(int id, FileType fileType)
{
    switch(fileType)
    {
        case FileType::Sales:
        {
            deletePrimary(salesPrimaryIndex, id);
        } break;

        case FileType::Customer:
        {
            deletePrimary(customerPrimaryIndex, id);
        } break;

        case FileType::Medicine:
        {
            deletePrimary(medicinePrimaryIndex, id);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}
