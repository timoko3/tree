#include "protectionTree.h"
#include "general/file.h"

#include "general/debug.h"
#define DEBUG

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

static const char* GRAPH_DUMP_DOT_FILE_NAME = "graphDumps/graphDump.dot";
static const char* CONVERT_TO_IMAGE_COMMAND = "dot -Tpng graphDumps/graphDump.dot -o graphDumps/graph%d.png";
const size_t CONVERSION_COMMAND_SIZE = 61;

static size_t logCount = 0;

const char* TREE_COLOR        = "#785946ff";
const char* LEAF_COLOR        = "#70c07cff";
const char* LEAF_BORDER_COLOR = "#035068ff";
const char* FONT_COLOR        = "#001effff";

static void initGraphNodes(const treeNode_t* node, FILE* graphFilePtr);
static void printGraphNodeLeft(const treeNode_t* node, FILE* graphFilePtr);
static void printGraphNodeRight(const treeNode_t* node, FILE* graphFilePtr);

void treeGraphDump(tree_t* tree){
    assert(tree);

    logCount++;    

    fileDescription graphDump = {
        GRAPH_DUMP_DOT_FILE_NAME,
        "wb"
    };

    FILE* graphFilePtr = myOpenFile(&graphDump);
    assert(graphFilePtr);

    fprintf(graphFilePtr, "digraph G {\n");
    // fprintf(graphFilePtr, "rankdir=LR\n");
    fprintf(graphFilePtr, "bgcolor=\"transparent\"\n");

    fprintf(graphFilePtr, "nodesep = 1;\n");
    fprintf(graphFilePtr, "ranksep = 1\n");

    fprintf(graphFilePtr, "\tnode [shape=Mrecord, style=\"filled\", fillcolor=\"%s\", fontcolor=\"%s\", color=\"%s\", penwidth=4, fontname=\"Menlo\", fontsize=30];\n\n", LEAF_COLOR, FONT_COLOR, LEAF_BORDER_COLOR);

    initGraphNodes(tree->root, graphFilePtr);

    printGraphNodeLeft(tree->root, graphFilePtr);
    fprintf(graphFilePtr, "[color=\"%s\", arrowsize=1.5, penwidth=7, weight=1000];\n", TREE_COLOR);
    printGraphNodeRight(tree->root, graphFilePtr);
    fprintf(graphFilePtr, "[color=\"%s\", arrowsize=1.5, penwidth=7, weight=1000];\n", TREE_COLOR);

    fprintf(graphFilePtr, "}\n");

    fclose(graphFilePtr);
    
    char convertToImageCommandString[CONVERSION_COMMAND_SIZE];

    sprintf(convertToImageCommandString, CONVERT_TO_IMAGE_COMMAND, logCount);   

    system((const char*) convertToImageCommandString);
}

static void initGraphNodes(const treeNode_t* node, FILE* graphFilePtr){
    assert(node);
    assert(graphFilePtr);

    fprintf(graphFilePtr, "\tnode%d [label=\"{address = %p | data = %d | left = %p | right = %p} \"];\n", 
        (treeVal_t)(uintptr_t) node, 
        node, 
        node->data, 
        node->left, 
        node->right);

    if(node->left){
        initGraphNodes(node->left, graphFilePtr);
    }

    if(node->right){
        initGraphNodes(node->right, graphFilePtr);
    }
}

static void printGraphNodeLeft(const treeNode_t* node, FILE* graphFilePtr){
    assert(node);
    assert(graphFilePtr);

    fprintf(graphFilePtr, "node%d ", (treeVal_t)(uintptr_t) node); 
    if(node->left){
        fprintf(graphFilePtr, "->");
        printGraphNodeLeft(node->left, graphFilePtr);
    }

}

static void printGraphNodeRight(const treeNode_t* node, FILE* graphFilePtr){
    assert(node);
    assert(graphFilePtr);

    fprintf(graphFilePtr, "node%d ", (treeVal_t)(uintptr_t) node); 
    if(node->right){
        fprintf(graphFilePtr, "->");
        printGraphNodeRight(node->right, graphFilePtr);
    }

}