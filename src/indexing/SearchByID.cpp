#include "../../include/index.h"

int SearchByID(int id, char fileChar)
{
    switch(fileChar)
    {
        case 'S':
        {
            for(int i = 0; i < salesPrimaryIndex.size(); i++)
            {
                if(salesPrimaryIndex[i].id == id)
                    return salesPrimaryIndex[i].offset;
            }
        } break;

        case 'C':
        {
            for(int i = 0; i < customerPrimaryIndex.size(); i++)
            {
                if(customerPrimaryIndex[i].id == id)
                    return customerPrimaryIndex[i].offset;
            }
        } break;

        case 'M':
        {
            for(int i = 0; i < medicinePrimaryIndex.size(); i++)
            {
                if(medicinePrimaryIndex[i].id == id)
                    return medicinePrimaryIndex[i].offset;
            }
        } break;

        default:
            cout << "error!\n";
            break;
    }

    return -1; // not found
}