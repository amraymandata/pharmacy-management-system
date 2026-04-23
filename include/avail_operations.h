#ifndef AVAIL_OPERATIONS_H
#define AVAIL_OPERATIONS_H

#include <fstream>
#include "medicine.h"

using namespace std;



// search avail list for first suitable deleted space
int firstFit(
fstream& file,
int neededSize
);


// reuse deleted space for insertion
void add_available(
fstream& file,
Medicine med
);


// show deleted spaces chain
void viewAvailList(
string filename
);


// optional: remove used node from avail list
void removeFromAvailList(
fstream& file,
int offset
);

#endif