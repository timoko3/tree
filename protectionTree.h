#ifndef TREE_PROTECTION_H
#define TREE_PROTECTION_H

#include "generalTree.h"

#include <stdio.h>

// listStatus verifyList(list_t* list, const char* function, const char* file, const int line);

// void htmlLog(list_t* list, const char* callFileName, const char* callFuncName, int callLine,
//                            const char* callCase, const char* actionName, listVal_t parameter);
// void listDumpBasic(list_t* list, FILE* stream);
void htmlLog(tree_t* tree, const char* callFileName, const char* callFuncName, int callLine,
             const char* callCase, const char* actionName, long long parameter);
void treeGraphDump(tree_t* tree);

#endif /* TREE_PROTECTION_H */