#include "Latex.cpp"
#include "Latex.h"
#include "calculate.cpp"
#include "calculate.h"
#include "differentiator.cpp"
#include "differentiator.h"
#include "tree.cpp"
#include "tree.h"
#include "tree_dump.cpp"

int main() {
    diff_error_t error_status = DIFF_OK;

    tree_t tree = {};
    error_status = TREE_INIT(&tree);

    tree_dump(&tree);
    error_status = get_tree(&tree, "exp.txt");

    tree_dump(&tree);

    FILE* tex_file = fopen("LaTex.tex", "w");

    error_status = fwrite_tex_intro(tex_file);
    error_status = calc_expr(&tree, tex_file);
    tree_dump(&tree);


    error_status = differential_mode(&tree, tex_file);
    tree_dump(&tree);

    error_status = fprintf_tex_end(tex_file);

    tree_destroy(&tree);

    return error_status;
}