#include "tree.h"

#include "Latex.h"
#include "string.h"
#include "sys\stat.h"

diff_error_t tree_init(tree_t* tree) {
    if (tree == NULL) {
    }
    tree->root = NULL;
    return DIFF_OK;
}

diff_error_t tree_destroy(tree_t* tree) {
    if (tree == NULL) {
    }
    destroy_all_nodes(tree->root);
    tree->root = NULL;
    return DIFF_OK;
}

diff_error_t destroy_all_nodes(tree_node_t* node) {
    if (node == NULL)
        return DIFF_OK;

    destroy_all_nodes(node->left);
    destroy_all_nodes(node->right);

    free(node);
    return DIFF_OK;
}

diff_error_t get_tree(tree_t* tree, const char* file) {
    diff_error_t error = DIFF_OK;

    if (tree == NULL) {
        //
    }

    if (check_file(file)) {
        //
    }

    char* buffer = read_from_file(file);
    if (buffer == NULL) {
    }

    int cur_pos = 0;
    error = fill_tree_struct(tree->root, tree, buffer, &cur_pos);

    free(buffer);
    return error;
}

int check_file(const char* file) {
    struct stat statistic;

    if (stat(file, &statistic) == -1) {
        return 1;
    } else if (statistic.st_size == 0) {
        return 1;
    }

    return 0;
}

char* read_from_file(const char* file) {
    FILE* fp = fopen(file, "r");
    if (fp == NULL) {
        printf("CAN'T OPEN FILE\n");
        return NULL;
    }

    size_t file_size = get_file_size(file);
    char* buffer = (char*)calloc(file_size + 1, sizeof(char));
    if (buffer == NULL) {
        fclose(fp);
        return buffer;
    }

    int read_elems = fread(buffer, sizeof(char), file_size, fp);
    buffer[read_elems] = '\0';

    fclose(fp);

    return buffer;
}

size_t get_file_size(const char* file) {
    struct stat statistic;
    stat(file, &statistic);
    return statistic.st_size;
}

diff_error_t fill_tree_struct(tree_node_t* node, tree_t* tree, char* text, int* pos) {
    diff_error_t error = DIFF_OK;

    while (text[*pos] == ' ') (*pos)++;

    if (text[*pos] == '(') {
        (*pos)++;
        tree_node_t* node_ptr = (tree_node_t*)calloc(1, sizeof(tree_node_t));
        if (node_ptr == NULL) {
            //
        }

        error = link_nodes(tree, node_ptr, node);
        if (error)
            return error;

        error = fill_tree_struct(node_ptr, tree, text, pos);
        if (error)
            return error;

        error = create_node(node_ptr, text, pos, tree, node);
        if (error)
            return error;

        error = fill_tree_struct(node_ptr, tree, text, pos);
        if (error)
            return error;

        while (text[*pos] == ' ') (*pos)++;

        if (text[*pos] == ')')
            *pos += 1;
    }

    return error;
}

diff_error_t link_nodes(tree_t* tree, tree_node_t* node_ptr, tree_node_t* cur_node) {
    if (tree == NULL) {
        //
    }

    if (tree->root == NULL) {
        tree->root = node_ptr;
        return DIFF_OK;
    }

    if (cur_node->left == NULL)
        cur_node->left = node_ptr;
    else
        cur_node->right = node_ptr;

    return DIFF_OK;
}

diff_error_t create_node(tree_node_t* node_ptr, char* text, int* pos, tree_t* tree, tree_node_t* cur_node) {
    diff_error_t error = DIFF_OK;

    error = fill_node(node_ptr, text, pos);
    if (error)
        return error;

    if (node_ptr->type == VAR && CHECK_POIZON(var_array[(node_ptr)->data.var - 1].value.digit)) {
        printf("Enter value %s: ", var_array[(node_ptr->data).var - 1].data);
        scanf("%lg", &(var_array[(node_ptr->data).var - 1].value.digit));
    }

    return error;
}

diff_error_t fill_node(tree_node_t* node, char* data, int* pos) {
    if (node == NULL || data == NULL) {
        // b
    }

    char buff[50] = {};
    int read_elems = 0;

    sscanf(data + *pos, " %[^ )(]%n", buff, &read_elems);
    *pos += read_elems;

    if (sscanf(buff, "%lg", &(node->data).digit) == 1) {
        node->type = CONST;
    } else {
        for (size_t i = 0; i < sizeof(var_array) / sizeof(var_array[0]); ++i) {
            if (!strcmp(buff, var_array[i].data)) {
                node->data.var = var_array[i].code;
                node->type = VAR;
                break;
            }
        }

        for (size_t i = 0; i < sizeof(op_array) / sizeof(op_array[0]); ++i) {
            if (!strcmp(buff, op_array[i].data)) {
                node->data.op = op_array[i].code;
                node->type = OP;
                break;
            }
        }
    }

    return DIFF_OK;
}

int compare_doubles(double num1, double num2) {
    const double eps = 1e-5;
    if (abs(num1 - num2) < eps)
        return 1;

    return 0;
}

diff_error_t calc_expr(tree_t* tree, FILE* file) {
    diff_error_t error = DIFF_OK;

    fprintf_count_intro_tex(file, tree);

    tree_t calc_tree = {};
    error = tree_init(&calc_tree);
    if (error) {
        return error;
    }

    calc_tree.root = copy_node(tree->root);
    error = calc_cur_node(calc_tree.root);
    if (error) {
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

    if (node == NULL)
        return DIFF_OK;

    if ((node->left != NULL) && ((node->left)->type == OP)) {
        error = calc_cur_node(node->left);
        if (error)
            return error;
    }

    if ((node->right != NULL) && ((node->right)->type == OP)) {
        error = calc_cur_node(node->right);
        if (error)
            return error;
    }

    tree_elem_t operand_1 = POIZON;
    tree_elem_t operand_2 = POIZON;
    tree_elem_t result = POIZON;

    error = get_operands(node, &operand_1, &operand_2);
    if (error)
        return error;

    result = function_array[(node->data).op - 1](operand_1, operand_2);

    error = change_cur_node(node, result);
    if (error)
        return error;

    return error;
}

diff_error_t get_operands(tree_node_t* node, tree_elem_t* operand_1, tree_elem_t* operand_2) {
    diff_error_t error = DIFF_OK;

    if (node == NULL)
        return DIFF_OK;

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