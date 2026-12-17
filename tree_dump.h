#ifndef DUMP_H
#define DUMP_H

#ifdef TREE_DEBUG
const char* error_message[] = {
    "No errors",
    "Tree pointer is NULL",
    "Memory allocation failed",
    "Tree is already destroyed",
    "Tree is already initialized",
    "Node pointer is NULL",
    "File pointer is NULL",
    "Wrong parent pointer in right child",
    "Wrong parent pointer in left child",
    "Damaged leaf node",
    "Node value is null",
};

void tree_dump(tree_t* tree);
void dump_in_log(tree_t* tree);
void dump_error_info(tree_t* tree, FILE* fp);
void dump_tree_info(tree_t* tree, FILE* fp);
#endif

#endif