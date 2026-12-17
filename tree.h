#ifndef TREE_H
#define TREE_H

#include "math.h"
#include "stdio.h"
#include "stdlib.h"

typedef double tree_elem_t;

#define CHECK_POIZON(argument) isnan(argument)
#define CHECK_EQUAL(arg1, arg2) compare_doubles(arg1, arg2)
const tree_elem_t POIZON = NAN;

enum diff_error_t {
    DIFF_OK = 0,
    NULL_NODE_GIVEN = 1,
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

diff_error_t tree_init(tree_t* tree);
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

diff_error_t calc_expr(tree_t* tree, FILE* file);
tree_node_t* copy_node(tree_node_t* node);
diff_error_t calc_cur_node(tree_node_t* node);
diff_error_t get_operands(tree_node_t* node, tree_elem_t* operand_1, tree_elem_t* operand_2);
diff_error_t change_cur_node(tree_node_t* node, tree_elem_t result);

tree_elem_t tree_add(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_subt(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_div(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_mult(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_pow(tree_elem_t operand_1, tree_elem_t operand_2);

tree_elem_t tree_cos(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_tan(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_sin(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_ctan(tree_elem_t operand_1, tree_elem_t operand_2);

tree_elem_t tree_sinh(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_cosh(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_tanh(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_ctanh(tree_elem_t operand_1, tree_elem_t operand_2);

tree_elem_t tree_log(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_ln(tree_elem_t operand_1, tree_elem_t operand_2);
tree_elem_t tree_exp(tree_elem_t operand_1, tree_elem_t operand_2);

tree_elem_t (*function_array[])(tree_elem_t operand_1,
                                tree_elem_t operand_2) = {
    &tree_add,
    &tree_subt,
    &tree_div,
    &tree_mult,
    &tree_pow,
    &tree_cos,
    &tree_tan,
    &tree_sin,
    &tree_ctan,
    &tree_sinh,
    &tree_cosh,
    &tree_tanh,
    &tree_ctanh,
    &tree_log,
    &tree_ln,
    &tree_exp,
};
#endif