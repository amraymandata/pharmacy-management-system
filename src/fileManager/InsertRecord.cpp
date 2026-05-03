#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"

void AddToPrimaryIndex(int id, int offset);
void AddToSecondaryIndex(char name[], int id);
template <typename T>
void FileManager<T>::insertRecord(const T &record, fstream &file  , char fileChar)
{
    int header;

    file.seekg(0, ios::beg);
    file.read((char *)&header, sizeof(header));
    int newSize = record.recordSize();

    int prev = -1;
    int curr = header;

    while (curr != -1)
    {
        file.seekg(curr, ios::beg);
        char mark;
        int next;
        int size;

        file.read(&mark, sizeof(mark));
        file.read((char *)&next, sizeof(next));
        file.read((char *)&size, sizeof(size));

        if (size >= newSize)
        {
            file.seekp(curr, ios::beg);
            record.write(file);
            if (prev == -1)
            {
                file.seekp(0, ios::beg);
                file.write((char *)&next, sizeof(next));
            }
            else
            {
                file.seekp(prev + 1, ios::beg);
                file.write((char *)&next, sizeof(next));
            }
            int id = record.getPrimaryKey();
            int name = record.getSecondaryKey();
            AddToPrimaryIndex(id, curr ,fileChar);
            AddToSecondaryIndex(name, id , fileChar);
            return;
        }

        prev = curr;
        curr = next;
    }
    file.seekp(0, ios::end);
    record.write(file);
    int id = record.getPrimaryKey();
    char  name[50] = record.getSecondaryKey();
    int offset  = file.tellp();
    AddToPrimaryIndex(id, offset , fileChar);
    AddToSecondaryIndex(name, id , fileChar);
}