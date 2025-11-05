#ifndef GENERAL_TREE_H
#define GENERAL_TREE_H

#include <limits.h>

typedef int treeVal_t;

const treeVal_t TREE_POISON = INT_MAX;

struct treeNode_t{
    treeVal_t data;
    treeNode_t* right;
    treeNode_t* left;
};

// struct tree{
//     treeNode_t*   elem;
// };

#endif /* GENERAL_TREE_H */ 