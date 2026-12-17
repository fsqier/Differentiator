#include "differentiator.h"
#include "calculate.h"
#include "Latex.h"

diff_error_t differential_mode(tree_t* tree, FILE* file) {
    diff_error_t error = DIFF_OK;

    tree_t diff_tree = {};
    error = TREE_INIT(&diff_tree);
    if (error) {
        VERIFY_ERROR(tree, error);
        return error;
    }

    fprintf_diff_intro(file, tree);

    error = fwrite_diff_steps(file, &diff_tree, tree, 1);
    if (error) {
        VERIFY_ERROR(tree, error);
        return error;
    }

    fprintf_diff_end(file, &diff_tree, 1);

    error = tree_destroy(&diff_tree);
    if (error) {
        VERIFY_ERROR(tree, error);
        return error;
    }

    return error;
}

tree_node_t* diff_node(FILE* file, tree_node_t* node) {
    if (node == NULL)
        return NULL;

    switch (node->type) {
        case CONST:
            _TEX(_CONST(0));
        case VAR:
            _TEX(_CONST(1));
        case OP:
            switch ((node->data).op) {
                case ADD:
                    _TEX(_ADD(_DL, _DR));
                case SUB:
                    _TEX(_SUB(_DL, _DR));
                case MUL:
                    _TEX(_ADD(_MUL(_DL, _CR), _MUL(_DR, _CL)));
                case DIV:
                    _TEX(_DIV(_SUB(_MUL(_DL, _CR), _MUL(_DR, _CL)), _MUL(_CR, _CR)));
                case LN:
                    _TEX(_DIV(_DL, _CL));
                case EXP:
                    _TEX(_MUL(_DL, _EXP(_CL)));
                case LOG:
                    _TEX(_DIV(_SUB(_MUL(_DIV(_DR, _CR), _LN(_CL)), _MUL(_DIV(_DL, _CL), _LN(_CR))), _MUL(_LN(_CL), _LN(_CL))));
                case POW:
                    if (_TYPE(_R) == CONST) {
                        _TEX(_MUL(_MUL(_CR, _POW(_CL, _SUB(_CR, _CONST(1)))), _DL));
                    } else {
                        _TEX(_MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_DIV(_DL, _CL), _CR))));
                    }
                case COS:
                    _TEX(_MUL(_MUL(_CONST(-1), _SIN(_CL)), _DL));
                case SIN:
                    _TEX(_MUL(_COS(_CL), _DL));
                case TAN:
                    _TEX(_MUL(_DIV(_CONST(1), _POW(_COS(_CL), _CONST(2))), _DL));
                case CTAN:
                    _TEX(_MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SIN(_CL), _CONST(2))), _DL)));
                case COSH:
                    _TEX(_MUL(_SINH(_CL), _DL));
                case SINH:
                    _TEX(_MUL(_COSH(_CL), _DL));
                case TANH:
                    _TEX(_MUL(_DIV(_CONST(1), _POW(_COSH(_CL), _CONST(2))), _DL));
                case CTANH:
                    _TEX(_MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SINH(_CL), _CONST(2))), _DL)));
                default:
                    return NULL;
            }
        default:
            return NULL;
    }
    return NULL;
}

tree_node_t* new_node(node_type_e type, node_data data, tree_node_t* left, tree_node_t* right) {
    tree_node_t* new_node = (tree_node_t*)calloc(1, sizeof(tree_node_t));

    if (new_node == NULL)
        return NULL;

    new_node->left = left;
    new_node->right = right;
    new_node->type = type;
    new_node->data = data;

    return new_node;
}

diff_error_t tree_traversal(tree_node_t* node) {
    diff_error_t error = DIFF_OK;

    size_t changes = 1;
    while (changes > 0) {
        changes = 0;
        error = const_folding(node, &changes);
        if (error)
            return error;

        error = remove_unnecessary(node, &changes);
        if (error)
            return error;
    }

    return error;
}

diff_error_t const_folding(tree_node_t* node, size_t* changes) {
    diff_error_t error = DIFF_OK;

    if (node == NULL)
        return error;

    if (_R != NULL && _TYPE(_R) == OP) {
        error = const_folding(_R, changes);
        if (error)
            return error;
    }

    if (_L != NULL && _TYPE(_L) == OP) {
        error = const_folding(_L, changes);
        if (error)
            return error;
    }

    if (_R != NULL && _L != NULL) {
        if (_TYPE(_R) == CONST && _TYPE(_L) == CONST) {
            error = calc_cur_node(node);
            if (error)
                return error;

            if (changes != NULL)
                (*changes)++;
        }
    }

    return error;
}

diff_error_t remove_unnecessary(tree_node_t* node, size_t* changes) {
    diff_error_t error = DIFF_OK;

    if (node == NULL)
        return NULL_NODE;

    if (_R != NULL && _TYPE(_R) == OP) {
        error = remove_unnecessary(_R, changes);
        if (error)
            return error;
    }

    if (_L != NULL && _TYPE(_L) == OP) {
        error = remove_unnecessary(_L, changes);
        if (error)
            return error;
    }

    if (_TYPE(node) == OP) {
        if (_L != NULL && _R != NULL && (_TYPE(_L) == CONST || _TYPE(_R) == CONST)) {
            if (_CHECK(MUL, 1, _C_N))
                _REMOVE(_C_N, _O_N);
            else if (_CHECK(MUL, 0, _C_N))
                _REMOVE(_O_N, _C_N);
            else if (_CHECK(ADD, 0, _C_N))
                _REMOVE(_C_N, _O_N);
            else if (_CHECK(POW, 1, _C_N)) {
                if (_C_N == _R)
                    _REMOVE(_C_N, _O_N);
                else
                    _REMOVE(_O_N, _C_N);
            } else if (_CHECK(POW, 0, _C_N)) {
                if (_C_N == _R) {
                    _REMOVE(_O_N, _C_N);
                    _CHANGE_DATA(node, 1);
                } else
                    _REMOVE(_O_N, _C_N);
            }

            else if (_CHECK(DIV, 1, _C_N) && _C_N == _R)
                _REMOVE(_C_N, _O_N);
            else if (_CHECK(DIV, 0, _C_N) && _C_N == _L)
                _REMOVE(_O_N, _C_N);
            else if (_CHECK(SUB, 0, _C_N) && _C_N == _R)
                _REMOVE(_C_N, _O_N);
        } else if (_L != NULL && _R == NULL && _TYPE(_L) == CONST && _CHECK(EXP, 0, _L)) {
            _REMOVE(_R, _L);
            _CHANGE_DATA(node, 1);
        }
    }

    return error;
}

diff_error_t fold_node(tree_node_t* node, tree_node_t* removable, tree_node_t* tight_up, size_t* changes) {
    diff_error_t error = DIFF_OK;

    if (node == NULL || removable == NULL || tight_up == NULL)
        return NULL_NODE;

    if (changes != NULL)
        (*changes)++;

    if (removable != NULL) {
        error = destroy_all_nodes(removable);
        if (error)
            return error;
    }

    node->type = tight_up->type;
    node->data = tight_up->data;

    node->left = tight_up->left;
    node->right = tight_up->right;

    free(tight_up);

    return error;
}
