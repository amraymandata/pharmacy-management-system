#ifndef AVAIL_OPERATIONS_H
#define AVAIL_OPERATIONS_H

#include <fstream>
#include <string>
using namespace std;

class Medicine;  // forward declaration


int firstFit(fstream& file,int neededSize);


void add_available(fstream& file,Medicine med);


// show deleted spaces chain
void viewAvailList(string filename);


// optional: remove used node from avail list
void removeFromAvailList(fstream& file,int offset);

#endif