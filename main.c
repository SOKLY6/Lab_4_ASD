#include <stdio.h>
#include "comparators.h"
#include "errors.h"
#include "menu.h"
#include "tree_utils.h"

#define LINE_SIZE 256

static void print_error_message(int res)
{
    switch (res)
    {
    case ALLOCATION_MEMORY_ERROR:
        printf("allocation memory error\n");
        break;
    case REALLOCATION_MEMORY_ERROR:
        printf("reallocation memory error\n");
        break;
    case PTR_NULL:
        printf("ptr null\n");
        break;
    case STACK_IS_EMPTY:
        printf("stack is empty\n");
        break;
    case STACK_NOT_INIT:
        printf("stack not init\n");
        break;
    case TREE_NOT_INIT:
        printf("tree not init\n");
        break;
    case TREE_IS_EMPTY:
        printf("tree is empty\n");
        break;
    case INCORRECT_VALUE_ERROR:
        printf("incorrect value error\n");
        break;
    case OPENING_FILE_ERROR:
        printf("opening file error\n");
        break;
    case VALUE_ERROR:
        printf("value error\n");
        break;
    case INCORRECT_DATA_FORMAT:
        printf("incorrect data format\n");
        break;
    case INCORRECT_KEY_VALUE_FORMAT:
        printf("incorrect key value format\n");
        break;
    default:
        printf("unknown error\n");
        break;
    }
}

static int process_command(Tree *tree, const char *line)
{
    int operation;
    int parsed;
    char key[TREE_KEY_SIZE];
    char extra[LINE_SIZE];
    double value;

    parsed = sscanf(line, "%d", &operation);
    if (parsed != 1) {
        return INCORRECT_DATA_FORMAT;
    }

    switch (operation)
    {
    case 1:
        parsed = sscanf(line, "%d %6s %lf %255s", &operation, key, &value, extra);
        if (parsed != 3) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        if (!is_valid_key(key)) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        parsed = insert_node(tree, key, value);
        if (parsed == 2) {
            printf("key already exists\n");
            return 1;
        }
        if (parsed != 0) {
            printf("incorrect value error\n");
            return 1;
        }
        return 0;

    case 2:
        parsed = sscanf(line, "%d %6s %255s", &operation, key, extra);
        if (parsed != 2) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        if (!is_valid_key(key)) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        if (delete_node(tree, key) != 0) {
            printf("value error\n");
            return 1;
        }
        return 0;

    case 3:
        parsed = sscanf(line, "%d %255s", &operation, extra);
        if (parsed != 1) {
            return INCORRECT_DATA_FORMAT;
        }
        print_tree(tree->root, 0);
        return 0;

    case 4:
        parsed = sscanf(line, "%d %6s %255s", &operation, key, extra);
        if (parsed != 2) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        if (!is_valid_key(key)) {
            return INCORRECT_KEY_VALUE_FORMAT;
        }
        if (find_value(tree, key, &value) != 0) {
            printf("value error\n");
            return 1;
        }
        printf("%s -> %.6f\n", key, value);
        return 0;

    default:
        return INCORRECT_DATA_FORMAT;
    }
}

int main(int argc, char **argv)
{
    FILE *file;
    Tree tree;
    int res;
    int status;
    char line[LINE_SIZE];

    res = init_tree(&tree, compare_value);
    if (res) {
        print_error_message(res);
        return res;
    }

    if (argc > 1) {
        status = 0;
        file = fopen(argv[1], "r");
        if (file == NULL) {
            print_error_message(OPENING_FILE_ERROR);
            destroy_tree(&tree);
            return OPENING_FILE_ERROR;
        }

        while (fgets(line, sizeof(line), file) != NULL) {
            if (line[0] == '\n' || line[0] == '\0') {
                continue;
            }
            res = process_command(&tree, line);
            if (res) {
                if (res < 0) {
                    print_error_message(res);
                }
                status = 1;
            }
        }

        fclose(file);
        destroy_tree(&tree);
        return status;
    } else {
        res = run_menu(&tree);
        if (res) {
            print_error_message(res);
        }
    }

    destroy_tree(&tree);
    return res;
}
