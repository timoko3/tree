#ifndef TREE_PROTECTION_H
#define TREE_PROTECTION_H

#include "generalTree.h"

#include <stdio.h>

const char* GRAPH_DUMP_DOT_FILE_NAME = "graphDumps/graphDump.dot";
const char* CONVERT_TO_IMAGE_COMMAND = "dot -Tpng graphDumps/graphDump.dot -o graphDumps/graph%d.png";

// listStatus verifyList(list_t* list, const char* function, const char* file, const int line);

// void htmlLog(list_t* list, const char* callFileName, const char* callFuncName, int callLine,
//                            const char* callCase, const char* actionName, listVal_t parameter);
// void listDumpBasic(list_t* list, FILE* stream);
void treeGraphDump(treeNode_t* treeNode);

#endif /* TREE_PROTECTION_H */