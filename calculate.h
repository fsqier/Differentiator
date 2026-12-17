#ifndef CALC_H
#define CALC_H

#include "tree.h"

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

tree_elem_t (*function_array[])(tree_elem_t operand_1, tree_elem_t operand_2) = {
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