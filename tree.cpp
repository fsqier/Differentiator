#include "tree.h"

#include "Latex.h"
#include "string.h"
#include "sys\stat.h"


diff_error_t tree_init(tree_t* tree ON_DEBUG(, const char* file, const char* func, const char* name, int line)) {
    if (tree == NULL) {
        return NULL_TREE_PTR;
    }
    tree->root = NULL;

#ifdef TREE_DEBUG
    tree->birth_file = file;
    tree->birth_func = func;
    tree->name = name;
    tree->birth_line = line;
    tree->error = DIFF_OK;
    tree->error_file = NULL;
    tree->error_func = NULL;
    tree->error_line = 0;
#endif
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
        VERIFY_ERROR(tree, NULL_TREE_PTR);
        return NULL_TREE_PTR;
    }

    char* buffer = read_from_file(file);
    if (buffer == NULL) {
        VERIFY_ERROR(tree, BAD_CALLOC);
        return BAD_CALLOC;
    }

    int cur_pos = 0;
    error = fill_tree_struct(tree->root, tree, buffer, &cur_pos);

    if (error) {
        VERIFY_ERROR(tree, error);
        return error;
    }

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
        return NULL_TREE_PTR;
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
        return NULL_NODE;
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