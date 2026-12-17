#include "Latex.cpp"
#include "Latex.h"
#include "tree.cpp"
#include "tree.h"

int main() {
    diff_error_t error_status = DIFF_OK;

    // Create a tree
    tree_t tree = {};

    error_status = tree_init(&tree);

    if (error_status != DIFF_OK) {
        printf("Tree initialization failed\n");
        return 1;
    }

    // Read the expression from a file
    error_status = get_tree(&tree, "exp.txt");

    if (error_status != DIFF_OK) {
        printf("Failed to read the expression\n");
        tree_destroy(&tree);
        return 1;
    }

    // Create a LaTeX file
    FILE* tex_file = fopen("LaTex.tex", "w");

    if (tex_file == NULL) {
        printf("Failed to create LaTex.tex\n");
        tree_destroy(&tree);
        return 1;
    }

    // Write the beginning of the document
    error_status = fwrite_tex_intro(tex_file);

    // Calculate the original expression
    if (error_status == DIFF_OK) {
        error_status = calc_expr(&tree, tex_file);
    }

    // Differentiate the expression
    if (error_status == DIFF_OK) {
        error_status = differential_mode(&tree, tex_file);
    }

    if (error_status != DIFF_OK) {
        fclose(tex_file);
        tree_destroy(&tree);
        printf("Calculation or differentiation failed\n");
        return 1;
    }

    // Close the document and run LaTeX
    error_status = fprintf_tex_end(tex_file);

    tree_destroy(&tree);

    return error_status;
}