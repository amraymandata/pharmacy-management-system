#ifndef AVAIL_OPERATIONS_H
#define AVAIL_OPERATIONS_H

#include <fstream>
#include <string>
using namespace std;
struct DeletedNode{
int nextOffset;
int size;
};

/*
Searches the Avail List using First Fit strategy
and returns the offset of the first suitable free
space for the new record.
Returns -1 if no suitable space exists.
*/
int firstFit(fstream& file,int neededSize);

/*
Inserts a medicine record using available deleted
spaces if possible.
Uses First Fit reuse, otherwise appends at end.
*/
void add_available(fstream& file,Medicine med);


/*
Displays all deleted spaces currently stored
inside the Avail List for testing/debugging.
*/
void viewAvailList(string filename);


/*
Removes a reused free block from the Avail List
after it has been allocated for a new record.
*/
void removeFromAvailList(fstream& file,int offset);
bool isRecordDeleted(fstream& file);
#endif