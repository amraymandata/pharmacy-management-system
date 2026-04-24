#include <fstream>
#include <iostream>
#include "medicine.h"
using namespace std;
int firstFit(fstream& file,int neededSize){
    Header cur = readHeader(file);
    while(cur.offset !=-1)
    { 
        if(cur.size >= neededSize){
            return cur.offset;
        }
        file.seekg(cur.offset+1,ios::beg);
        file.read((char*)&cur,sizeof(Header));

    }
    return -1;
};


void add_available(fstream& file,Medicine med){
    int size = med.recordSize();
    int firstfit = firstFit(file,size);
    if(firstfit != -1){
        removeFromAvailList(file,firstfit);
        file.seekp(firstfit,ios::beg);
        med.write(file);
    }
    else{
        file.seekp(0,ios::end);
        med.write(file);
    }
};


// show deleted spaces chain
void viewAvailList(string filename);


// optional: remove used node from avail list
void removeFromAvailList(fstream& file,int targetOffset)
{
    Header head=readHeader(file);

    if(head.offset==targetOffset)
    {
       file.seekg(targetOffset+1);

       Header next;
       file.read((char*)&next,sizeof(Header));

       writeHeader(file,next);
       return;
    }

    int prevOffset=head.offset;

    while(prevOffset!=-1)
    {
        file.seekg(prevOffset+1);

        Header prevNode;
        file.read((char*)&prevNode,sizeof(Header));

        if(prevNode.offset==targetOffset)
        {
            Header targetNode;

            file.seekg(targetOffset+1);
            file.read((char*)&targetNode,sizeof(Header));

            prevNode.offset=targetNode.offset;

            file.seekp(prevOffset+1);
            file.write((char*)&prevNode,sizeof(Header));

            return;
        }

        prevOffset=prevNode.offset;
    }
}
