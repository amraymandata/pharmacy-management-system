#include <iostream>
#include <fstream>
#include <cstring> // FIXED: added for strcpy
#include "../../include/pharmacySystem.h"

// FIXED: removed wrong forward declarations - already in index.h with correct signatures
template <typename T>
void FileManager<T>::insertRecord(const T &record, fstream &file  , char fileChar)
{
    int header = -1;

    file.clear();
    file.seekg(0, ios::beg);
    if (!file.read((char *)&header, sizeof(header)))
    {
        file.clear();
        file.seekp(0, ios::beg);
        file.write((char *)&header, sizeof(header));
    }

    int newSize = const_cast<T&>(record).recordSize(); // FIXED: const_cast to call non-const recordSize()
    if (newSize <= 0)
    {
        cout << "Invalid record size\n";
        return;
    }

    int prev = -1;
    int curr = header;

    file.clear();
    file.seekg(0, ios::end);
    streampos fileEnd = file.tellg();
    if (fileEnd == streampos(-1))
    {
        cout << "Invalid file position\n";
        return;
    }

    while (curr != -1)
    {
        if (curr < (int)sizeof(int) || static_cast<streamoff>(curr) >= fileEnd)
        {
            // FIX: corrupted free-list offset; stop following invalid offsets
            header = -1;
            file.clear();
            file.seekp(0, ios::beg);
            file.write((char *)&header, sizeof(header));
            break;
        }

        file.clear();
        file.seekg(curr, ios::beg);
        char mark;
        int next;
        int size;

        if (!file.read(&mark, sizeof(mark)) ||
            !file.read((char *)&next, sizeof(next)) ||
            !file.read((char *)&size, sizeof(size)) ||
            mark != '*' ||
            size <= 0)
        {
            // FIX: invalid deleted-record metadata must not be reused
            header = -1;
            file.clear();
            file.seekp(0, ios::beg);
            file.write((char *)&header, sizeof(header));
            break;
        }

        if (size >= newSize)
        {
            file.clear();
            file.seekp(curr, ios::beg);
            
            // Clear the entire freed space with zeros to avoid data corruption
            char padding[8192];
            memset(padding, 0, sizeof(padding));
            int remainingSize = size;
            while (remainingSize > 0)
            {
                int chunkSize = min(remainingSize, (int)sizeof(padding));
                file.write(padding, chunkSize);
                remainingSize -= chunkSize;
            }
            
            // Now write the new record at the beginning of the freed space
            file.clear();
            file.seekp(curr, ios::beg);
            const_cast<T&>(record).Write(file); // FIXED: write -> Write, const_cast
            
            // If there's leftover space, add it to the free list (if size > newSize)
            int leftoverSize = size - newSize;
            if (leftoverSize > (int)(sizeof(char) + 2 * sizeof(int)))
            {
                // Create a new free block with the leftover space
                int leftoverOffset = curr + newSize;
                file.clear();
                file.seekp(leftoverOffset, ios::beg);
                
                char deleteMark = '*';
                file.write(&deleteMark, sizeof(char));
                file.write((char *)&next, sizeof(int));
                file.write((char *)&leftoverSize, sizeof(int));
            }
            else
            {
                // Update the free list to skip this block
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

        if (next != -1 && (next < (int)sizeof(int) || static_cast<streamoff>(next) >= fileEnd))
        {
            // FIX: corrupted next pointer; stop traversal before invalid seek
            break;
        }

        curr = next;
    }

    file.clear();
    file.seekp(0, ios::end);
    streampos offsetPosition = file.tellp();
    if (offsetPosition == streampos(-1))
    {
        cout << "Invalid file position\n";
        return;
    }

    int offset  = (int)offsetPosition; // FIXED: moved offset before Write so it captures start position
    const_cast<T&>(record).Write(file); // FIXED: write -> Write, const_cast
    int id = const_cast<T&>(record).getPrimaryKey(); // FIXED: const_cast
    string nameStr = const_cast<T&>(record).getSecondaryKey(); // FIXED: type string not char[50]
    char name[50]; // FIXED: proper char array
    strncpy(name, nameStr.c_str(), 49); // FIXED
    name[49] = '\0'; // FIXED
    AddToPrimaryIndex(id, offset , fileChar);
    AddToSecondaryIndex(name, id , fileChar);
}
