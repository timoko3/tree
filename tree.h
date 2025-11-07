#ifndef TREE_H
#define TREE_H

#include "generalTree.h"

typedef treeNode_t* curAnchorNode;

curAnchorNode treeCtor(tree_t* tree);
curAnchorNode treeDtor(tree_t* tree);

curAnchorNode treeSortInsert(tree_t* tree, treeVal_t insertVal);

void printPreOrder(const treeNode_t* node);
void printInOrder(const treeNode_t* node);
void printPostOrder(const treeNode_t* node);

#endif /* TREE_H */