#ifndef PHARMACYSYTEM_H
#define PHARMACYSYTEM_H
#include "database.h"
#include "index.h"
#include "fileManager.h"

// Template implementations must be visible at instantiation point
#include "../src/fileManager/DeleteById.cpp"
#include "../src/fileManager/DeleteByName.cpp"
#include "../src/fileManager/InsertRecord.cpp"
#include "../src/fileManager/SearchByID.cpp"
#include "../src/fileManager/UpdateByID.cpp"
#include "../src/fileManager/UpdateByName.cpp"
#include "../src/fileManager/searchByName.cpp"

#endif 