#include "protectionTree.h"
#include "general/file.h"

#include <assert.h>

void treeGraphDump(treeNode_t* treeNode){
    assert(treeNode);

    fileDescription graphDump = {
        GRAPH_DUMP_DOT_FILE_NAME,
        "wb"
    };

    FILE* graphFilePtr = myOpenFile(&graphDump);
    assert(graphFilePtr);

    fprintf(graphFilePtr, "digraph G {\n");
    fprintf(graphFilePtr, "rankdir=LR\n");
    fprintf(graphFilePtr, "bgcolor=\"transparent\"\n");

    fprintf(graphFilePtr, "nodesep = 1;\n");
    fprintf(graphFilePtr, "ranksep = 1\n");

    fprintf(graphFilePtr, "\tnode [shape=record, style=\"filled\", fillcolor=\"#FFA089\", fontcolor=\"black\", color=\"#007CAD\", penwidth=2.5, fontname=\"Tahoma\", fontsize=25];\n\n");

    fprintf(graphFilePtr, "\tnode%d [label=\"addr = %p | data = %d | {left = %p | right = %p} \"];\n", treeNode, treeNode, treeNode->data, treeNode->left, treeNode->right);
    fprintf(graphFilePtr, "\tnode%d");
}