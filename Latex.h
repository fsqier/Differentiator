#ifndef LATEX_H
#define LATEX_H

#include "tree.h"

diff_error_t fwrite_tex_intro(FILE* file);
diff_error_t fprintf_tex_end(FILE* file);
diff_error_t fprintf_tree(FILE* file, tree_t* tree);
diff_error_t fprintf_current_node(FILE* file, tree_node_t* node);
diff_error_t fprintf_count_intro_tex(FILE* file, tree_t* tree);
diff_error_t fprintf_count_result_tex(FILE* file, tree_t* tree);
diff_error_t fprintf_diff_intro(FILE* file, tree_t* tree);
diff_error_t fwrite_diff_steps(FILE* file, tree_t* diff_tree, tree_t* start_tree, size_t derivative_number);
diff_error_t fprintf_diff_end(FILE* file, tree_t* tree, size_t derivative_number);

#endif