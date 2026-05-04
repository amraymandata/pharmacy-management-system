#include <iostream>
#include <fstream>
#include <cstring> // FIXED: added for strcpy
#include "../../include/pharmacySystem.h"

// FIXED: removed wrong forward declarations - already in index.h with correct signatures
template <typename T>
void FileManager<T>::insertRecord(const T &record, fstream &file  , char fileChar)
{
    int header;

    file.seekg(0, ios::beg);
    file.read((char *)&header, sizeof(header));
    int newSize = const_cast<T&>(record).recordSize(); // FIXED: const_cast to call non-const recordSize()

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
            const_cast<T&>(record).Write((ofstream&)file); // FIXED: write -> Write, const_cast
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
            int id = const_cast<T&>(record).getPrimaryKey(); // FIXED: const_cast
            string nameStr = const_cast<T&>(record).getSecondaryKey(); // FIXED: changed int to string
            char name[50]; // FIXED: proper char array conversion
            strncpy(name, nameStr.c_str(), 49); // FIXED
            name[49] = '\0'; // FIXED
            AddToPrimaryIndex(id, curr ,fileChar);
            AddToSecondaryIndex(name, id , fileChar);
            return;
        }

        prev = curr;
        curr = next;
    }
    file.seekp(0, ios::end);
    int offset  = (int)file.tellp(); // FIXED: moved offset before Write so it captures start position
    const_cast<T&>(record).Write((ofstream&)file); // FIXED: write -> Write, const_cast
    int id = const_cast<T&>(record).getPrimaryKey(); // FIXED: const_cast
    string nameStr = const_cast<T&>(record).getSecondaryKey(); // FIXED: type string not char[50]
    char name[50]; // FIXED: proper char array
    strncpy(name, nameStr.c_str(), 49); // FIXED
    name[49] = '\0'; // FIXED
    AddToPrimaryIndex(id, offset , fileChar);
    AddToSecondaryIndex(name, id , fileChar);
}