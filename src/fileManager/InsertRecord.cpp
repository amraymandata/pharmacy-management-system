#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"

template <typename T>
void FileManager<T>::insertRecord(const T &record, fstream &file, char fileChar)
{
    int header;
    file.seekg(0, ios::beg);
    file.read((char *)&header, sizeof(header));

    int newSize = record.recordSize();
    cerr << "DEBUG: insertRecord - recordSize = " << newSize << ", header = " << header << endl;  // DEBUG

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
            record.Write(file);
            int leftoverSize = size - newSize;
            if (leftoverSize > 0)
            {
                file.seekp(curr + newSize, ios::beg);

                char hash = '#';
                for (int i = 0; i < leftoverSize; i++)
                {
                    file.write(&hash, sizeof(hash));
                }
            }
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
            string name = record.getSecondaryKey();
            char namearr[50];
            strncpy(namearr, name.c_str(), 49);
            namearr[49] = '\0';
            AddToPrimaryIndex(id, curr, fileChar);
            AddToSecondaryIndex(namearr, id, fileChar);
            return;
        }
        prev = curr;
        curr = next;
    }

    file.seekp(0, ios::end);
    int offset = file.tellp();
    cerr << "DEBUG: Writing record at offset " << offset << endl;  // DEBUG
    record.Write(file);
    int id = record.getPrimaryKey();
    string name = record.getSecondaryKey();
    char namearr[50];
    strncpy(namearr, name.c_str(), 49);
    namearr[49] = '\0';
    AddToPrimaryIndex(id, offset, fileChar);
    AddToSecondaryIndex(namearr, id, fileChar);
}