#ifndef FILEMANGER_H
#define FILEMANGER_H
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "database.h"
#include "index.h"
using namespace std;

template <class T>
struct FileTraits;

template <>
struct FileTraits<Medicine>
{
    static constexpr FileType type = FileType::Medicine;
};

template <>
struct FileTraits<Customer>
{
    static constexpr FileType type = FileType::Customer;
};

template <>
struct FileTraits<Sales>
{
    static constexpr FileType type = FileType::Sales;
};

template <class T>
class FileManager
{
public:
    void deleteByID(int id, fstream &file);
    void deleteByName(string name, fstream &file);
    void updateByID(int id, const T &newObj, fstream &file);
    void updateByName(string name, const T &newObj, fstream &file);
    void insertRecord(const T &record, fstream &file);
    int getRecordSize(fstream &file, int offset);
    bool searchByID(int id, int &offset);
    bool searchByName(string name , int ids[]);
};

template <class T>
int FileManager<T>::getRecordSize(fstream &file, int offset)
{
    streampos currentGet = file.tellg();
    file.clear();
    file.seekg(offset, ios::beg);

    T record;
    record.Read(file);
    if (!file)
    {
        file.clear();
        if (currentGet != streampos(-1))
            file.seekg(currentGet);
        return -1;
    }

    int size = static_cast<int>(file.tellg()) - offset;
    file.clear();
    if (currentGet != streampos(-1))
        file.seekg(currentGet);
    return size;
}

template <class T>
bool FileManager<T>::searchByID(int id, int &offset)
{
    offset = GetOffset(id, FileTraits<T>::type);
    return offset != -1;
}

template <class T>
bool FileManager<T>::searchByName(string name, int ids[])
{
    vector<int> foundIds;
    GetIDsByName(name, foundIds, FileTraits<T>::type);
    for (size_t i = 0; i < foundIds.size(); ++i)
        ids[i] = foundIds[i];
    if (!foundIds.empty())
        ids[foundIds.size()] = -1;
    return !foundIds.empty();
}

template <class T>
void FileManager<T>::insertRecord(const T &record, fstream &file)
{
    if (!file)
    {
        cout << "File is not open\n";
        return;
    }

    int header = -1;
    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() < static_cast<streamoff>(sizeof(header)))
    {
        file.clear();
        file.seekp(0, ios::beg);
        file.write(reinterpret_cast<const char *>(&header), sizeof(header));
        file.flush();
    }
    else
    {
        file.seekg(0, ios::beg);
        file.read(reinterpret_cast<char *>(&header), sizeof(header));
        if (!file)
        {
            file.clear();
            header = -1;
        }
    }

    int newSize = record.recordSize();
    int prev = -1;
    int curr = header;

    while (curr != -1)
    {
        file.clear();
        file.seekg(curr, ios::beg);
        char mark = '\0';
        int next = -1;
        int size = 0;

        file.read(&mark, sizeof(mark));
        file.read(reinterpret_cast<char *>(&next), sizeof(next));
        file.read(reinterpret_cast<char *>(&size), sizeof(size));

        if (mark == '*' && size >= newSize)
        {
            file.seekp(curr, ios::beg);
            record.Write(file);
            if (prev == -1)
            {
                file.seekp(0, ios::beg);
                file.write(reinterpret_cast<const char *>(&next), sizeof(next));
            }
            else
            {
                file.seekp(prev + static_cast<int>(sizeof(char)), ios::beg);
                file.write(reinterpret_cast<const char *>(&next), sizeof(next));
            }

            AddToPrimaryIndex(record.getPrimaryKey(), curr, FileTraits<T>::type);
            AddToSecondaryIndex(record.getSecondaryKey(), record.getPrimaryKey(), FileTraits<T>::type);
            file.flush();
            return;
        }

        prev = curr;
        curr = next;
    }

    file.clear();
    file.seekp(0, ios::end);
    int offset = static_cast<int>(file.tellp());
    record.Write(file);
    AddToPrimaryIndex(record.getPrimaryKey(), offset, FileTraits<T>::type);
    AddToSecondaryIndex(record.getSecondaryKey(), record.getPrimaryKey(), FileTraits<T>::type);
    file.flush();
}

template <class T>
void FileManager<T>::deleteByID(int id, fstream &file)
{
    int offset = GetOffset(id, FileTraits<T>::type);
    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }

    int header = -1;
    file.clear();
    file.seekg(0, ios::beg);
    file.read(reinterpret_cast<char *>(&header), sizeof(header));
    if (!file)
    {
        file.clear();
        header = -1;
    }

    int recSize = getRecordSize(file, offset);
    if (recSize <= 0)
    {
        cout << "Could not read record\n";
        return;
    }

    file.clear();
    file.seekp(offset, ios::beg);
    char mark = '*';
    file.write(&mark, sizeof(mark));
    file.write(reinterpret_cast<const char *>(&header), sizeof(header));
    file.write(reinterpret_cast<const char *>(&recSize), sizeof(recSize));

    file.seekp(0, ios::beg);
    file.write(reinterpret_cast<const char *>(&offset), sizeof(offset));
    file.flush();

    DeleteFromPrimaryIndex(id, FileTraits<T>::type);
    DeleteFromSecondaryIndexByID(id, FileTraits<T>::type);
}

template <class T>
void FileManager<T>::deleteByName(string name, fstream &file)
{
    vector<int> ids;
    GetIDsByName(name, ids, FileTraits<T>::type);
    if (ids.empty())
    {
        cout << "This name was not found\n";
        return;
    }

    for (int id : ids)
        deleteByID(id, file);
}

template <class T>
void FileManager<T>::updateByID(int id, const T &newObj, fstream &file)
{
    int offset = GetOffset(id, FileTraits<T>::type);
    if (offset == -1)
    {
        cout << "ID not found\n";
        return;
    }

    int oldSize = getRecordSize(file, offset);
    int newSize = newObj.recordSize();
    if (oldSize <= 0)
    {
        cout << "Could not read record\n";
        return;
    }

    if (newSize <= oldSize)
    {
        file.clear();
        file.seekp(offset, ios::beg);
        newObj.Write(file);
        file.flush();

        DeleteFromPrimaryIndex(id, FileTraits<T>::type);
        DeleteFromSecondaryIndexByID(id, FileTraits<T>::type);
        AddToPrimaryIndex(newObj.getPrimaryKey(), offset, FileTraits<T>::type);
        AddToSecondaryIndex(newObj.getSecondaryKey(), newObj.getPrimaryKey(), FileTraits<T>::type);
    }
    else
    {
        deleteByID(id, file);
        insertRecord(newObj, file);
    }
}

template <class T>
void FileManager<T>::updateByName(string name, const T &newObj, fstream &file)
{
    vector<int> ids;
    GetIDsByName(name, ids, FileTraits<T>::type);
    if (ids.empty())
    {
        cout << "This name was not found\n";
        return;
    }

    for (int id : ids)
        updateByID(id, newObj, file);
}

#endif
