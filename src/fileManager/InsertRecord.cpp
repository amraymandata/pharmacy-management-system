#include <iostream>
#include <fstream>
#include "../../include/pharmacySystem.h"

void AddToPrimaryIndex(int id, int offset);
void AddToSecondaryIndex(char name[], int id);
template <typename T>
void FileManager<T>::insertRecord(const T &record, fstream &file  , char fileChar)
{
    int header = -1;

    file.clear();
    file.seekg(0, ios::beg);
<<<<<<< HEAD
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
=======
    file.read((char *)&header, sizeof(header));
    int newSize = record.recordSize();
>>>>>>> 2c76f4ff585464b7585939be7d48e0a1518ea400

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
<<<<<<< HEAD
            const_cast<T&>(record).Write(file); // FIXED: write -> Write, const_cast
=======
            record.write(file);
>>>>>>> 2c76f4ff585464b7585939be7d48e0a1518ea400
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

        if (next != -1 && (next < (int)sizeof(int) || static_cast<streamoff>(next) >= fileEnd))
        {
            // FIX: corrupted next pointer; stop traversal before invalid seek
            break;
        }

        curr = next;
    }

    file.clear();
    file.seekp(0, ios::end);
<<<<<<< HEAD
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
=======
    record.write(file);
    int id = record.getPrimaryKey();
    int name = record.getSecondaryKey();
>>>>>>> 2c76f4ff585464b7585939be7d48e0a1518ea400
    AddToPrimaryIndex(id, offset , fileChar);
    AddToSecondaryIndex(name, id , fileChar);
}
