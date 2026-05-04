#include "../../include/index.h"


void AddToPrimaryIndex(int id, int offset, char fileChar)
{
    checkflag=true;
    switch(fileChar)
    {
        case 'S':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            salesPrimaryIndex.push_back(newEntry);
            sort(salesPrimaryIndex.begin(), salesPrimaryIndex.end(), [](PrimaryIndex a, PrimaryIndex b) {
                return a.id < b.id;
            });
        } break;

        case 'C':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            customerPrimaryIndex.push_back(newEntry);
            sort(customerPrimaryIndex.begin(), customerPrimaryIndex.end(), [](PrimaryIndex a, PrimaryIndex b) {
                return a.id < b.id;
            });
        } break;

        case 'M':
        {
            PrimaryIndex newEntry;
            newEntry.id = id;
            newEntry.offset = offset;
            medicinePrimaryIndex.push_back(newEntry);
            sort(medicinePrimaryIndex.begin(), medicinePrimaryIndex.end(), [](PrimaryIndex a, PrimaryIndex b) {
                return a.id < b.id;
            });
        } break;

        default:
            cout << "error!\n";
            break;
         }
}