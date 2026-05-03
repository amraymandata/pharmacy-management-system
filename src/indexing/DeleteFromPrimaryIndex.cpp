#include <iostream>
#include <vector>
#include "../../include/index.h"

using namespace std;

void DeleteFromPrimaryIndex(int id, char fileChar) 
{   
    switch(fileChar)
    {
        case 'S':
        {
            for(int i = 0; i < salesPrimaryIndex.size(); i++)
            {
                if(salesPrimaryIndex[i].id == id) {
                    salesPrimaryIndex.erase(salesPrimaryIndex.begin() + i);
                    break; 
                }
            }
        } break;
        
        case 'C':
        {
            for(int i = 0; i < customerPrimaryIndex.size(); i++)
            {
                if(customerPrimaryIndex[i].id == id) {
                    customerPrimaryIndex.erase(customerPrimaryIndex.begin() + i);
                    break;
                }
            }
        } break;
        
        case 'M':
        {
            for(int i = 0; i < medicinePrimaryIndex.size(); i++)
            {
                if(medicinePrimaryIndex[i].id == id) {
                    medicinePrimaryIndex.erase(medicinePrimaryIndex.begin() + i);
                    break;
                }
            }
        } break;
        
        default:
            cout << "error!\n";
            break;
    }
}