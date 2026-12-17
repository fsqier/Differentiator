#include "Latex.h"
#include "calculate.h"


diff_error_t calc_expr(tree_t* tree, FILE* file) {
    diff_error_t error = DIFF_OK;

    fprintf_count_intro_tex(file, tree);

    tree_t calc_tree = {};
    error = TREE_INIT(&calc_tree);
    if (error) {
        VERIFY_ERROR(tree, error);
        DUMP_CALL(tree, error);
        return error;
    }

    calc_tree.root = copy_node(tree->root);
    error = calc_cur_node(calc_tree.root);
    if (error) {
        VERIFY_ERROR(tree, error);
        DUMP_CALL(tree, error);
        return error;
    }
    fprintf_count_result_tex(file, &calc_tree);
    tree_destroy(&calc_tree);
    return error;
}

tree_node_t* copy_node(tree_node_t* node) {
    if (node == NULL)
        return NULL;

    tree_node_t* new_node = (tree_node_t*)calloc(1, sizeof(tree_node_t));

    if (new_node == NULL)
        return NULL;

    new_node->type = node->type;
    new_node->data = node->data;

    if (node->left)
        new_node->left = copy_node(node->left);
    if (node->right)
        new_node->right = copy_node(node->right);

    return new_node;
}

diff_error_t calc_cur_node(tree_node_t* node) {
    diff_error_t error = DIFF_OK;

    if (node == NULL) {
        return NULL_NODE;
    }

    if ((node->left != NULL) && ((node->left)->type == OP)) {
        error = calc_cur_node(node->left);
        if (error) {
            return error;
        }
    }

    if ((node->right != NULL) && ((node->right)->type == OP)) {
        error = calc_cur_node(node->right);
        if (error) {
            return error;
        }
    }

    tree_elem_t operand_1 = POIZON;
    tree_elem_t operand_2 = POIZON;
    tree_elem_t result = POIZON;

    error = get_operands(node, &operand_1, &operand_2);
    if (error) {
        return error;
    }

    result = function_array[(node->data).op - 1](operand_1, operand_2);

    error = change_cur_node(node, result);
    if (error) {
        return error;
    }

    return error;
}

diff_error_t get_operands(tree_node_t* node, tree_elem_t* operand_1, tree_elem_t* operand_2) {
    diff_error_t error = DIFF_OK;

    if (node == NULL)
        return NULL_NODE;

    if ((node->left)->type == VAR)
        *operand_1 = var_array[((node->left)->data).var - 1].value.digit;
    else
        *operand_1 = ((node->left)->data).digit;

    if (node->right == NULL)
        *operand_2 = POIZON;
    else if ((node->right)->type == VAR)
        *operand_2 = var_array[((node->right)->data).var - 1].value.digit;
    else
        *operand_2 = ((node->right)->data).digit;

    return error;
}

diff_error_t change_cur_node(tree_node_t* node, tree_elem_t result) {
    diff_error_t error = DIFF_OK;

    if (node->left) {
        free(node->left);
        node->left = NULL;
    }

    if (node->right) {
        free(node->right);
        node->right = NULL;
    }

    node->type = CONST;
    (node->data).digit = result;

    return error;
}

tree_elem_t tree_add(tree_elem_t operand_1, tree_elem_t operand_2) {
    return operand_1 + operand_2;
}

tree_elem_t tree_subt(tree_elem_t operand_1, tree_elem_t operand_2) {
    return operand_1 - operand_2;
}

tree_elem_t tree_div(tree_elem_t operand_1, tree_elem_t operand_2) {
    return operand_1 / operand_2;
}

tree_elem_t tree_mult(tree_elem_t operand_1, tree_elem_t operand_2) {
    return operand_1 * operand_2;
}

tree_elem_t tree_pow(tree_elem_t operand_1, tree_elem_t operand_2) {
    return pow(operand_1, operand_2);
}

tree_elem_t tree_cos(tree_elem_t operand_1, tree_elem_t operand_2) {
    return cos(operand_1);
}

tree_elem_t tree_tan(tree_elem_t operand_1, tree_elem_t operand_2) {
    return tan(operand_1);
}

tree_elem_t tree_sin(tree_elem_t operand_1, tree_elem_t operand_2) {
    return sin(operand_1);
}

tree_elem_t tree_ctan(tree_elem_t operand_1, tree_elem_t operand_2) {
    return 1 / tan(operand_1);
}

tree_elem_t tree_sinh(tree_elem_t operand_1, tree_elem_t operand_2) {
    return sinh(operand_1);
}

tree_elem_t tree_cosh(tree_elem_t operand_1, tree_elem_t operand_2) {
    return cosh(operand_1);
}

tree_elem_t tree_tanh(tree_elem_t operand_1, tree_elem_t operand_2) {
    return tanh(operand_1);
}

tree_elem_t tree_ctanh(tree_elem_t operand_1, tree_elem_t operand_2) {
    return 1 / tanh(operand_1);
}

tree_elem_t tree_log(tree_elem_t operand_1, tree_elem_t operand_2) {
    return log(operand_2) / log(operand_1);
}

tree_elem_t tree_ln(tree_elem_t operand_1, tree_elem_t operand_2) {
    return log(operand_1);
}

tree_elem_t tree_exp(tree_elem_t operand_1, tree_elem_t operand_2) {
    return tree_pow(M_E, operand_1);
}