#include "generalTree.h"
#include "general/debug.h"
#include "protectionTree.h"
#include "tree.h"

#include <stdio.h>
#include <malloc.h>

int main(void){

    #ifdef DEBUG
        printf("DEBUG MODE ON\n");
    #else
        printf("Release mode\n");
    #endif
    tree_t tree;

    treeCtor(&tree);

    treeSortInsert(&tree, 15);
    printInOrder(tree.root);
    printf("\n");
    treeSortInsert(&tree, 17);
    printInOrder(tree.root);
    printf("\n");
    treeSortInsert(&tree, 34);
    printInOrder(tree.root);
    printf("\n");
    treeSortInsert(&tree, 52);
    printInOrder(tree.root);
    printf("\n");
    treeSortInsert(&tree, 3);
    printInOrder(tree.root);
    printf("\n");    

    treeDtor(&tree);
}