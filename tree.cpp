#include "tree.h"

#include <assert.h>
#include <stdio.h>

void printNode(const treeNode_t* node){
    assert(node);

    printf("(");
    printf("%d", node->data);

    if(node->left){
        printNode(node->left);
    }
    if(node->right){
        printNode(node->right);
    }

    printf(")");
}