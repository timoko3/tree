#include "generalTree.h"
#include "general/debug.h"
#include "protectionTree.h"

#include <stdio.h>
#include <malloc.h>

int main(void){
    tree_t tree;

    $
    tree.root = (treeNode_t*) calloc(1, sizeof(treeNode_t));
    printf("Выделенная память: %d\n", malloc_usable_size(tree.root));
    tree.root->left = (treeNode_t*) calloc(1, sizeof(treeNode_t));
    printf("Выделенная память: %d\n", malloc_usable_size(tree.root->left));
    tree.root->right = (treeNode_t*) calloc(1, sizeof(treeNode_t));
    printf("Выделенная память: %d\n", malloc_usable_size(tree.root->right));
    $
    tree.root->data = 10;
    tree.root->left->data = 7;
    tree.root->right->data = 121;
    tree.root->left->left = NULL;
    tree.root->left->right = NULL;
    tree.root->right->left = NULL;
    tree.root->right->right = NULL;

    log(&tree, "before", "test", 12);
    // treeGraphDump(&tree);
    
    $
    free(tree.root->left);
    free(tree.root->right);
    free(tree.root);
    $
}