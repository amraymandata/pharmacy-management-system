#include "../../include/index.h"


void AddToPrimaryIndex(int id, int offset, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            salesPrimaryIndex.push_back(newEntry);
        } break;

        case 'C':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            customerPrimaryIndex.push_back(newEntry);
        } break;

        case 'M':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            medicinePrimaryIndex.push_back(newEntry);
        } break;

        default:
            cout << "error!\n";
            break;
    }
}