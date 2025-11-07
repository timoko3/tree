#ifndef GENERAL_TREE_H
#define GENERAL_TREE_H

#include <stddef.h>
#include <limits.h>

typedef int treeVal_t;

const treeVal_t TREE_POISON = INT_MAX;

struct treeNode_t{
    treeVal_t data;
    treeNode_t* right;
    treeNode_t* left;
};

struct tree_t{
    treeNode_t*   root;
    size_t        size;
};

#endif /* GENERAL_TREE_H */ 