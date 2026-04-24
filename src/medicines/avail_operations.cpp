#include <fstream>
#include <iostream>
#include "../../include/pharmacy_system.h"

using namespace std;




/*
Header contains ONLY top offset
-1 => empty avail list
*/
int firstFit(fstream& file, int neededSize)
{
    int header = readHeader(file);

    if(header == -1)
        return -1;

    int currentOffset = header;

    DeletedNode cur;

    while(currentOffset != -1)
    {
        /*
        deleted record format:
        [*][DeletedNode]
        so skip deletion mark
        */
        file.seekg(
            currentOffset + sizeof(char),
            ios::beg
        );

        file.read((char*)&cur,sizeof(DeletedNode));

        if(cur.size >= neededSize)
            return currentOffset;
        currentOffset = cur.nextOffset;
    }

    return -1;
}



void add_available(fstream& file,Medicine med)
{
    int size = med.recordSize();

    int fitOffset =
        firstFit(file,size);


    if(fitOffset != -1)
    {
        removeFromAvailList(file,fitOffset);

        file.seekp(fitOffset,ios::beg);

        med.write(file);
    }
    else
    {
        file.seekp(
            0,
            ios::end
        );

        med.write(file);
    }
}

void viewAvailList(string filename)
{
    fstream file(
        "data/" + filename,
        ios::in | ios::binary
    );

    if(!file.is_open())
    {
        cout<<"Cannot open file\n";
        return;
    }


    int currentOffset=
        readHeader(file);


    cout<<"=== Avail List ===\n";

    int nodeNum=1;

    while(currentOffset!=-1)
    {
        DeletedNode node;

        file.seekg(
            currentOffset+sizeof(char),
            ios::beg
        );

        file.read(
            (char*)&node,
            sizeof(DeletedNode)
        );


        cout
        <<"Node "<<nodeNum++
        <<" offset="
        <<currentOffset
        <<" size="
        <<node.size
        <<endl;


        currentOffset=
            node.nextOffset;
    }


    if(nodeNum==1)
        cout<<"(empty)\n";

    file.close();
}



void removeFromAvailList(
fstream& file,
int targetOffset
)
{
    int header=
        readHeader(file);


    /*
    if deleting top node
    */
    if(header==targetOffset)
    {
        DeletedNode topNode;

        file.seekg(
            targetOffset+sizeof(char),
            ios::beg
        );

        file.read(
            (char*)&topNode,
            sizeof(DeletedNode)
        );

        /*
        header becomes next node
        */
        writeHeader(
            file,
            topNode.nextOffset
        );

        return;
    }



    int prevOffset=header;

    while(prevOffset!=-1)
    {
        DeletedNode prevNode;

        file.seekg(
            prevOffset+sizeof(char),
            ios::beg
        );

        file.read(
            (char*)&prevNode,
            sizeof(DeletedNode)
        );


        if(prevNode.nextOffset==targetOffset)
        {
            DeletedNode targetNode;

            file.seekg(
                targetOffset+sizeof(char),
                ios::beg
            );

            file.read(
                (char*)&targetNode,
                sizeof(DeletedNode)
            );


            /*
            bypass target node
            */
            prevNode.nextOffset=
                targetNode.nextOffset;


            file.seekp(
                prevOffset+sizeof(char),
                ios::beg
            );

            file.write(
                (char*)&prevNode,
                sizeof(DeletedNode)
            );

            return;
        }

        prevOffset=
            prevNode.nextOffset;
    }
}
bool isRecordDeleted(fstream& file)
{
    char mark;

    file.read(&mark,1);
    file.seekg(-1,ios::cur);
    return (mark=='*');
}