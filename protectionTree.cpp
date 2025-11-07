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

const char* TREE_BRANCH_COLOR = "#785946ff";
const char* LEAF_COLOR        = "#70c07cff";
const char* LEAF_BORDER_COLOR = "#035068ff";
const char* FONT_COLOR        = "#001effff";

const size_t START_SCALE_GRAPH_DUMP = 10;
const size_t SCALE_INCREASE_COEF    = 2.5;
const size_t SCALE_MAX              = 85;
const size_t SCALE_MIN              = 20;

static void initGraphNodes(const treeNode_t* node, FILE* graphFilePtr);
static void printGraphNodeLeft(const treeNode_t* node, FILE* graphFilePtr);
static void printGraphNodeRight(const treeNode_t* node, FILE* graphFilePtr);

// listClassicalStatus verifyList(listClassical_t* list, const char* function, const char* file, const int line){
//     if(list == NULL){
//         LPRINTF("list — нулевой указатель\n");  
//     } 
//     else{
//         if(list->dummy == NULL){  
//             assignErrorStruct(list, CLASSICAL_NULL_POINTER);
//             LPRINTF("dummy — нулевой указатель\n");
//         }
//         else if(!addressValidityCheck(list)){
//             assignErrorStruct(list, CLASSICAL_NON_VALID_INDEXES);
//         }
//         else if(!connectivityCheck(list)){
//             assignErrorStruct(list, CLASSICAL_LIST_NOT_CONNECTED);
//         }

//         else{
//             assignErrorStruct(list, CLASSICAL_PROCESS_OK);
//             return CLASSICAL_PROCESS_OK;
//         }
//     }
//     LPRINTF("%s\n", list->status.text);
//     htmlLog(list, file, function, line, "error", "verification", -1);
//     return list->status.type;
// }

void htmlLog(tree_t* tree, const char* callFileName, const char* callFuncName,
              int callLine, const char* callCase, const char* actionName, long long parameter){
    assert(tree);
    assert(callFileName);
    assert(callFuncName);
    assert(callCase);
    assert(actionName);

    fileDescription logFile = {};
    if (logCount == 0)
        logFile = (fileDescription){ LOG_FILE_NAME, "wb" };
    else
        logFile = (fileDescription){ LOG_FILE_NAME, "ab" };

    FILE* logFilePtr = myOpenFile(&logFile);
    assert(logFilePtr);

    if (logCount == 0)
    {
        fprintf(logFilePtr,
            "<!DOCTYPE html><html lang=\"ru\"><head>"
            "<meta charset=\"utf-8\">"
            "<title>Tree Dump</title>"
            "<style>"
            "body{font-family:'Consolas','Menlo',monospace;background:#f7f9fb;color:#222;"
            "margin:16px;font-size:15px;line-height:1.4;}"
            ".dump{border-left:6px solid #007cad;background:#fff;border-radius:8px;"
            "padding:10px 14px;margin-bottom:20px;box-shadow:0 2px 8px rgba(0,0,0,0.06);}"
            ".header{font-size:1.1rem;margin-bottom:6px;font-weight:bold;color:#007cad;}"
            ".meta{font-size:0.9rem;color:#555;margin-bottom:8px;}"
            "table{border-collapse:collapse;width:auto;min-width:10%%;font-size:0.9rem;}"
            "th,td{border:1px solid #ccc;padding:4px 8px;text-align:left;}"
            "th{background:#eef3f7;font-weight:bold;}"
            "tr:nth-child(even){background:#fafafa;}"
            ".graph{text-align:center;margin-top:10px;}"
            "img{border-radius:6px;max-width:95%%;height:auto;}"
            ".badge{display:inline-block;background:#007cad;color:#fff;"
            "padding:2px 8px;border-radius:4px;font-size:0.85rem;margin-left:6px;}"
            "</style></head><body>\n");
    }

    fprintf(logFilePtr, "<div class=\"dump\">\n");
    fprintf(logFilePtr,
        "<div class=\"header\">%s <span class=\"badge\">%s</span></div>"
        "<div class=\"meta\">File: <b>%s</b> | Function: <b>%s</b> | Line: <b>%d</b></div>\n",
        actionName, callCase, callFileName, callFuncName, callLine);

    fprintf(logFilePtr, "<table><tbody>"
                        "<tr><th>Root</th><td>%p</td></tr>"
                        "<tr><th>Size</th><td>%lu</td></tr>"
                        "</tbody></table>\n",
                        tree->root, tree->size);

    double widthPercent = START_SCALE_GRAPH_DUMP +  (double)tree->size * SCALE_INCREASE_COEF;
    if (widthPercent > SCALE_MAX) widthPercent = SCALE_MAX;  
    if (widthPercent < SCALE_MIN) widthPercent = SCALE_MIN;  

    // Генерация картинки
    treeGraphDump(tree);

    fprintf(logFilePtr,
        "<div class=\"graph\">"
        "<a href=\"graphDumps/graph%zu.png\" target=\"_blank\">"
        "<img src=\"graphDumps/graph%zu.png\" style=\"width:%0.2f%%;\" alt=\"tree dump\"></a>"
        "<div class=\"meta-scale\">Scale: width = %.2f%%</div>"
        "</div>\n",
        logCount, logCount, widthPercent, widthPercent);

    fprintf(logFilePtr, "</div>\n");

    fclose(logFilePtr);
}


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
    fprintf(graphFilePtr, "bgcolor=\"transparent\"\n");

    fprintf(graphFilePtr, "nodesep = 1;\n");
    fprintf(graphFilePtr, "ranksep = 1\n");

    fprintf(graphFilePtr, "\tnode [shape=Mrecord, style=\"filled\", fillcolor=\"%s\", fontcolor=\"%s\", color=\"%s\", penwidth=4, fontname=\"Menlo\", fontsize=30];\n\n", LEAF_COLOR, FONT_COLOR, LEAF_BORDER_COLOR);

    initGraphNodes(tree->root, graphFilePtr);

    printGraphNodeLeft(tree->root, graphFilePtr);
    fprintf(graphFilePtr, "[color=\"%s\", arrowsize=1.5, penwidth=7, weight=1000];\n", TREE_BRANCH_COLOR);
    printGraphNodeRight(tree->root, graphFilePtr);
    fprintf(graphFilePtr, "[color=\"%s\", arrowsize=1.5, penwidth=7, weight=1000];\n", TREE_BRANCH_COLOR);

    fprintf(graphFilePtr, "root_label [shape=box, width = 2.4, height = 1.4, label=\"ROOT\", style=\"filled\", fillcolor=\"#BBDDEE\", color=\"%s\", penwidth = 6,  fontcolor=\"darkblue\", fontsize = 40];\n", TREE_BRANCH_COLOR);
    fprintf(graphFilePtr, "root_label -> node%d [color=\"%s\"  , arrowsize=2.5, penwidth=3];\n", (treeVal_t)(uintptr_t) tree->root, TREE_BRANCH_COLOR);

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