#include "../../include/index.h"

int GetOffset(int id, FileType fileType)
{
    auto findOffset = [id](const vector<PrimaryIndex>& index) {
        int low = 0;
        int high = static_cast<int>(index.size()) - 1;
        while(low <= high)
        {
            int mid = low + (high - low) / 2;
            if(index[mid].id == id)
                return index[mid].offset;
            if(index[mid].id < id)
                low = mid + 1;
            else
                high = mid - 1;
        }
        return -1;
    };

    switch(fileType)
    {
        case FileType::Sales:
        {
            return findOffset(salesPrimaryIndex);
        } break;

        case FileType::Customer:
        {
            return findOffset(customerPrimaryIndex);
        } break;

        case FileType::Medicine:
        {
            return findOffset(medicinePrimaryIndex);
        } break;

        default:
            cout << "error!\n";
            break;
    }

    return -1;
}
