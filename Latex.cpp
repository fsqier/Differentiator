#include "Latex.h"

#include "differentiator.h"

diff_error_t fwrite_tex_intro(FILE* file) {
    diff_error_t error = DIFF_OK;

    fprintf(file,
            "\\documentclass[a4paper, 12pt]{article}\n"
            "\\usepackage[utf8]{inputenc}\n"
            "\\usepackage[T2A]{fontenc}\n"
            "\\usepackage[russian]{babel}\n"
            "\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n"
            "\\sloppy\n"
            "\\binoppenalty=10\n"
            "\\relpenalty=10\n"
            "\\let\\oldcdot\\cdot\n"
            "\\renewcommand{\\cdot}{\\oldcdot\\allowbreak}\n"
            "\\mathchardef\\pluscode=\\mathcode`\\+\n"
            "\\mathcode`\\+=\"8000\n"
            "{\\catcode`\\+=\\active \\gdef+{\\pluscode\\allowbreak}}\n"
            "\\renewcommand{\\[}{\\begin{center}$}\n"
            "\\renewcommand{\\]}{$\\end{center}}\n"
            "\\begin{document}");
    fprintf(file,
            "{\\centering ДИФФЕРЕНЦИАТОР}\n\n");

    fflush(file);

    return error;
}

diff_error_t fprintf_tex_end(FILE* file) {
    diff_error_t error = DIFF_OK;

    fprintf(file, "\\end{document}\n");
    fclose(file);

    system("pdflatex -interaction=nonstopmode LaTex.tex");
    system("code LaTex.pdf");

    return error;
}

diff_error_t fprintf_tree(FILE* file, tree_t* tree) {
    diff_error_t error = DIFF_OK;

    error = fprintf_current_node(file, tree->root);
    if (error)
        return error;

    return error;
}

diff_error_t fprintf_current_node(FILE* file, tree_node_t* node) {
    if (node == NULL)
        return NULL_NODE_GIVEN;

    if (node->right == NULL && node->left == NULL) {
        if (node->type == CONST)
            fprintf(file, "%lg", (node->data).digit);
        else if (node->type == VAR)
            fprintf(file, "%s", var_array[(node->data).var - 1].data);
    } else if ((node->right == NULL && node->left != NULL) ||
               (node->data).op == DIV || (node->data).op == LOG) {
        if ((node->data).op == DIV)
            fprintf(file, "\\frac{");
        else if ((node->data).op == LOG)
            fprintf(file, "\\log_{");
        else {
            fprintf(file, "%s", op_array[(node->data).op - 1].data);
            fprintf(file, "(");
        }

        if (node->left) fprintf_current_node(file, node->left);

        if ((node->data).op == DIV)
            fprintf(file, "}{");
        else if ((node->data).op == LOG)
            fprintf(file, "} (");

        if (node->right) fprintf_current_node(file, node->right);

        if ((node->data).op == DIV)
            fprintf(file, "}");
        else
            fprintf(file, ")");

    } else {
        if ((node->data).op != MUL)
            fprintf(file, "(");

        if (node->left) fprintf_current_node(file, node->left);

        if ((node->data).op == POW)
            fprintf(file, ")");

        if ((node->data).op == MUL)
            fprintf(file, "\\cdot ");
        else
            fprintf(file, "%s", op_array[(node->data).op - 1].data);

        if ((node->data).op == POW)
            fprintf(file, "{");

        if (node->right) fprintf_current_node(file, node->right);

        if ((node->data).op == POW)
            fprintf(file, "}");
        else if ((node->data).op != MUL)
            fprintf(file, ")");
    }

    return DIFF_OK;
}

diff_error_t fprintf_count_intro_tex(FILE* file, tree_t* tree) {
    diff_error_t error = DIFF_OK;

    fprintf(file,
            "\\section{СЧИТАЛКА}"
            "Посчитаем наше выражение:");

    for (size_t i = 0; i < 3; i++) {
        if (!CHECK_POIZON(var_array[i].value.digit))
            fprintf(file, "\\[%s = %lg\\]\n\n", var_array[i].data, var_array[i].value.digit);
    }

    fprintf(file, "\\[y(x) = ");
    error = fprintf_tree(file, tree);
    if (error)
        return error;
    fprintf(file, " = ");

    return error;
}

diff_error_t fprintf_count_result_tex(FILE* file, tree_t* tree) {
    diff_error_t error = DIFF_OK;

    error = fprintf_tree(file, tree);
    if (error)
        return error;
    fprintf(file, "\\]");

    return error;
}

diff_error_t fprintf_diff_intro(FILE* file, tree_t* tree) {
    diff_error_t error = DIFF_OK;

    fprintf(file,
            "\\section{ДИФФЕРЕНЦИАТОР}"
            "Продифференцируем наше выражение:");

    fprintf(file, "\\[y(x) = ");
    error = fprintf_tree(file, tree);
    if (error)
        return error;
    fprintf(file, "\\]");

    return error;
}

diff_error_t fwrite_diff_steps(FILE* file, tree_t* diff_tree, tree_t* start_tree, size_t derivative_number) {
    diff_error_t error = DIFF_OK;

    fprintf(file, "\\centerline{\\textbf{ПОСЧИТАЕМ %zu-УЮ ПРОИЗВОДНУЮ}}",
            derivative_number);

    diff_tree->root = diff_node(file, start_tree->root);

    error = tree_traversal(diff_tree->root);
    if (error)
        return error;

    return error;
}

diff_error_t fprintf_diff_end(FILE* file, tree_t* tree, size_t derivative_number) {
    diff_error_t error = DIFF_OK;

    fprintf(file, "\\textbf{\\centerline{ГОТОВАЯ %zu ПРОИЗВОДНАЯ}}\n\n\\[y(x)^{(%zu)} = ", derivative_number, derivative_number);
    error = fprintf_tree(file, tree);
    if (error)
        return error;
    fprintf(file, "\\]");

    return error;
}