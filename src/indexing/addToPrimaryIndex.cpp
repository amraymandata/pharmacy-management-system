#include "../../include/index.h"


void AddToPrimaryIndex(int id, int offset, FileType fileType)
{
    auto addOrUpdate = [id, offset](vector<PrimaryIndex>& index) {
        for (auto& entry : index)
        {
            if (entry.id == id)
            {
                entry.offset = offset;
                sort(index.begin(), index.end());
                return;
            }
        }
        index.push_back({id, offset});
        sort(index.begin(), index.end());
    };

    switch(fileType)
    {
        case FileType::Sales:
        {
            addOrUpdate(salesPrimaryIndex);
        } break;

        case FileType::Customer:
        {
            addOrUpdate(customerPrimaryIndex);
        } break;

        case FileType::Medicine:
        {
            addOrUpdate(medicinePrimaryIndex);
        } break;

        default:
            cout << "error!\n";
            break;
         }
}
