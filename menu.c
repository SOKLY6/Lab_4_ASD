#include <stdio.h>
#include "menu.h"

#define MENU_LINE_SIZE 256

void menu(void) {
    printf("\nМЕНЮ\n");
    printf("1. Добавление узла\n");
    printf("2. Удаление узла\n");
    printf("3. Вывод дерева\n");
    printf("4. Поиск значения по ключу\n");
    printf("5. Выход из программы\n");
    printf("Выберите режим(введите цифру): ");
}

static int read_line(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 1;
    }
    return 0;
}

int run_menu(Tree *tree) {
    int operation;
    char key[TREE_KEY_SIZE];
    double value;
    char line[MENU_LINE_SIZE];
    char extra[MENU_LINE_SIZE];

    if (tree == NULL) {
        return 1;
    }

    while (1) {
        menu();
        if (read_line(line, sizeof(line)) != 0) {
            return 0;
        }

        if (sscanf(line, "%d %255s", &operation, extra) != 1) {
            fprintf(stderr, "Некорректный ввод команды\n");
            continue;
        }

        switch (operation) {
            case 1:
                printf("Введите ключ и значение: ");
                if (read_line(line, sizeof(line)) != 0) {
                    return 0;
                }
                if (sscanf(line, "%6s %lf %255s", key, &value, extra) != 2) {
                    fprintf(stderr, "Некорректный формат. Ожидается: <key> <value>\n");
                    break;
                }
                if (!is_valid_key(key)) {
                    fprintf(stderr, "Некорректный ключ\n");
                    break;
                }
                operation = insert_node(tree, key, value);
                if (operation == 2) {
                    fprintf(stderr, "Такой ключ уже существует\n");
                } else if (operation != 0) {
                    fprintf(stderr, "Не удалось добавить узел\n");
                }
                break;

            case 2:
                printf("Введите ключ: ");
                if (read_line(line, sizeof(line)) != 0) {
                    return 0;
                }
                if (sscanf(line, "%6s %255s", key, extra) != 1) {
                    fprintf(stderr, "Некорректный ключ\n");
                    break;
                }
                if (!is_valid_key(key)) {
                    fprintf(stderr, "Некорректный ключ\n");
                    break;
                }
                if (delete_node(tree, key) != 0) {
                    fprintf(stderr, "Ключ не найден\n");
                }
                break;

            case 3:
                print_tree(tree->root, 0);
                break;

            case 4:
                printf("Введите ключ: ");
                if (read_line(line, sizeof(line)) != 0) {
                    return 0;
                }
                if (sscanf(line, "%6s %255s", key, extra) != 1) {
                    fprintf(stderr, "Некорректный ключ\n");
                    break;
                }
                if (!is_valid_key(key)) {
                    fprintf(stderr, "Некорректный ключ\n");
                    break;
                }
                if (find_value(tree, key, &value) != 0) {
                    fprintf(stderr, "Ключ не найден\n");
                    break;
                }
                printf("%s -> %.6f\n", key, value);
                break;

            case 5:
                return 0;

            default:
                fprintf(stderr, "Неизвестный пункт меню\n");
                break;
        }
    }
}
