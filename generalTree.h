#ifndef GENERAL_TREE_H
#define GENERAL_TREE_H

#include <stddef.h>
#include <limits.h>

#define log(tree, callCase, actionName, parameter) htmlLog(tree, __FILE__, __FUNCTION__, __LINE__, callCase, actionName, parameter)

typedef int treeVal_t;

const treeVal_t TREE_POISON = INT_MAX;

// enum treeStatus{
//     TREE_PROCESS_OK,
//     TREE_NULL_POINTER,
//     TREE_CAPACITY_EXCEEDS_LIMIT,
//     TREE_BAD_MEMORY_ALLOCATION,
//     TREE_CAPACITY_IS_ZERO,
//     TREE_SIZE_EXCEEDS_CAPACITY,
//     TREE_NON_VALID_INDEXES,
//     TREE_LIST_NOT_CONNECTED
// };

// struct treeStatusDescription{
//     treeStatus type;
//     const char* text;
// };

// static struct treeStatusDescription treeStatuses[]{ 
//     {TREE_PROCESS_OK,                    "Все хорошо\n"},
//     {TREE_CAPACITY_EXCEEDS_LIMIT,        "Значение capacity превышает максимально возможное\n"}, 
//     {TREE_NULL_POINTER,                  "Указатели не должны быть нулевыми\n"},
//     {TREE_CAPACITY_IS_ZERO,              "Capacity равно 0\n"}, 
//     {TREE_BAD_MEMORY_ALLOCATION,         "Некорректное выделение памяти\n"},
//     // {TREE_NON_VALID_INDEXES,             "prev или next имеют значение не принадлежащее списку\n"},
//     // {TREE_NOT_CONNECTED,                 "Дерево не соединено или соединено не верно\n"}
// };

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