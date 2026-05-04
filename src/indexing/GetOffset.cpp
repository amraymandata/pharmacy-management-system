#include "../../include/index.h"

int GetOffset(int id, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            int low = 0, high = (int)salesPrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(salesPrimaryIndex[mid].id == id)
                    return salesPrimaryIndex[mid].offset;
                else if(salesPrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        case 'C':
        {
            int low = 0, high = (int)customerPrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(customerPrimaryIndex[mid].id == id)
                    return customerPrimaryIndex[mid].offset;
                else if(customerPrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        case 'M':
        {
            int low = 0, high = (int)medicinePrimaryIndex.size() - 1;
            while(low <= high)
            {
                int mid = (low + high) / 2;
                if(medicinePrimaryIndex[mid].id == id)
                    return medicinePrimaryIndex[mid].offset;
                else if(medicinePrimaryIndex[mid].id < id)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        } break;

        default:
            cout << "error!\n";
            break;
    }

    return -1; // not found
}
