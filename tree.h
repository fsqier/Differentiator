#ifndef TREE_H
#define TREE_H

#include "math.h"
#include "stdio.h"
#include "stdlib.h"

typedef double tree_elem_t;

#define CHECK_POIZON(argument) isnan(argument)
#define CHECK_EQUAL(arg1, arg2) compare_doubles(arg1, arg2)
const tree_elem_t POIZON = NAN;

#ifdef TREE_DEBUG
#define DUMP_CALL(tree, err) \
    if (tree != NULL) {      \
        tree->error = err;   \
    }                        \
    tree_dump(tree);
#define ON_DEBUG(...) __VA_ARGS__
#define TREE_INIT(tree) \
    tree_init(tree, __FILE__, __FUNCTION__, #tree, __LINE__);
#define VERIFY_ERROR(tree, error)    \
    tree->error_file = __FILE__;     \
    tree->error_func = __FUNCTION__; \
    tree->error_line = __LINE__;
#else
#define ON_DEBUG(...)
#define TREE_INIT(tree) \
    tree_init(tree);
#define VERIFY_ERROR(tree, error)
#define DUMP_CALL(tree, error)
#endif

enum diff_error_t {
    DIFF_OK = 0,
    NULL_TREE_PTR = 1,
    BAD_CALLOC = 2,
    NULL_FILE_POINT = 3,
    NULL_NODE = 4,
    WRONG_RIGHT_PARENTNESS = 5,
    WRONG_LEFT_PARENTNESS = 6,
    DAMAGED_LEAF_NODE = 7,
};

enum node_type_e {
    CONST = 1,
    VAR = 2,
    OP = 3,
};

enum var_type_e {
    X = 1,
    Y = 2,
    Z = 3,
};

enum op_type_e {
    ADD = 1,
    SUB = 2,
    DIV = 3,
    MUL = 4,
    POW = 5,
    COS = 6,
    TAN = 7,
    SIN = 8,
    CTAN = 9,
    SINH = 10,
    COSH = 11,
    TANH = 12,
    CTANH = 13,
    LOG = 14,
    LN = 15,
    EXP = 16
};

union node_data {
    var_type_e var;
    op_type_e op;
    double digit;
};

struct tree_node_t {
    tree_node_t* left;
    tree_node_t* right;
    node_data data;
    node_type_e type;
};

struct var_def {
    const char* data;
    var_type_e code;
    node_data value;
};

struct op_def {
    const char* data;
    op_type_e code;
};

var_def var_array[] = {
    {"x", X, {.digit = POIZON}},
    {"y", Y, {.digit = POIZON}},
    {"z", Z, {.digit = POIZON}},
};

const op_def op_array[] = {
    {"+", ADD},
    {"-", SUB},
    {"/", DIV},
    {"*", MUL},
    {"^", POW},
    {"cos", COS},
    {"tg", TAN},
    {"sin", SIN},
    {"ctg", CTAN},
    {"sinh", SINH},
    {"cosh", COSH},
    {"tgh", TANH},
    {"ctgh", CTANH},
    {"log", LOG},
    {"ln", LN},
    {"exp", EXP},
};

struct tree_t {
#ifdef TREE_DEBUG
    const char* birth_file;
    const char* name;
    const char* birth_func;
    int birth_line;

    const char* error_file;
    const char* error_func;
    int error_line;

    diff_error_t error;
#endif
    tree_node_t* root;
};

diff_error_t tree_init(tree_t* tree ON_DEBUG(, const char* file, const char* func, const char* name, int line));
diff_error_t tree_destroy(tree_t* tree);
diff_error_t destroy_all_nodes(tree_node_t* node);

int compare_doubles(double num1, double num2);

diff_error_t get_tree(tree_t* tree, const char* file);
int check_file(const char* file);
char* read_from_file(const char* file);
size_t get_file_size(const char* file);
diff_error_t fill_tree_struct(tree_node_t* node, tree_t* tree, char* text, int* pos);
diff_error_t link_nodes(tree_t* tree, tree_node_t* node_pts, tree_node_t* cur_node);
diff_error_t create_node(tree_node_t* node_ptr, char* text, int* pos, tree_t* tree, tree_node_t* cur_node);
diff_error_t fill_node(tree_node_t* node, char* data, int* pos);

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