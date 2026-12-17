#include "tree_dump.h"

#ifdef TREE_DEBUG

void tree_dump(tree_t* tree) {
    dump_in_log(tree);
}

void dump_in_log(tree_t* tree) {
    FILE* log = fopen("main.log", "a");

    if (log == NULL) {
        return;
    }
    fprintf(log, "\n\n");
    fprintf(log, "========================================\n");
    fprintf(log, "               TREE DUMP\n");
    fprintf(log, "========================================\n");

    dump_error_info(tree, log);

    if (tree == NULL) {
        return;
    }

    dump_tree_info(tree, log);

    fprintf(log, "\n");
    fprintf(log, "========================================\n");

    fclose(log);
}

void dump_error_info(tree_t* tree, FILE* fp) {
    fprintf(fp, "\nERROR INFORMATION:\n");

    fprintf(fp, "Error code: %d: %s in %s %s: %d\n", tree->error, error_message[tree->error],
            tree->error_file, tree->error_func, tree->error_line);
}

void dump_tree_info(tree_t* tree, FILE* fp) {
    fprintf(fp, "\nTREE INFORMATION:\n");
    fprintf(fp, "List: list_t %s = [%p] created by %s in %s: %d\n",
            tree->name, tree, tree->birth_func, tree->birth_file, tree->birth_line);
    fprintf(fp, "root pointer = [%p]\n", tree->root);
}

#endif