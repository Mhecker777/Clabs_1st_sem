#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "deque.h"
#include "sort.h"
#include "file_io.h"

static void print_deque(const char *label, const Deque *dq) {
    printf("%s", label);
    Node *cur = dq->head;
    while (cur != NULL) {
        printf("%d", cur->value);
        if (cur->next != NULL) {
            printf(" ");
        }
        cur = cur->next;
    }
    printf("\n");
}

static int ask_repeat(void) {
    char buf[32];
    while (1) {
        printf("\nХотите повторить работу? (y/n): ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0;
        }
        if ((buf[0] == 'y' || buf[0] == 'Y') && (buf[1] == '\n' || buf[1] == '\0')) {
            return 1;
        }
        if ((buf[0] == 'n' || buf[0] == 'N') && (buf[1] == '\n' || buf[1] == '\0')) {
            return 0;
        }
        printf("Некорректный ввод. Введите 'y' (да) или 'n' (нет).\n");
    }
}

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    if (argc > 1) {
        if (argc == 3 && strcmp(argv[1], "--file") == 0) {
            Deque orig;
            Deque sorted;
            deque_init(&orig);
            deque_init(&sorted);

            if (!file_load_deques(argv[2], &orig, &sorted)) {
                fprintf(stderr, "Ошибка: не удалось прочитать ряды из файла '%s'.\n", argv[2]);
                deque_free(&orig);
                deque_free(&sorted);
                return 1;
            }

            print_deque("Предыдущий введенный ряд: ", &orig);
            print_deque("Отсортированный ряд: ", &sorted);

            deque_free(&orig);
            deque_free(&sorted);
            return 0;
        }
        fprintf(stderr, "Использование:\n");
        fprintf(stderr, "  %s                 - интерактивный режим\n", argv[0]);
        fprintf(stderr, "  %s --file <имя>    - вывод рядов из файла\n", argv[0]);
        return 1;
    }

    char input[4096];
    const char *filename = "result.txt";

    do {
        printf("\n--- Интерактивный режим (Вариант 3: Дек) ---\n");
        printf("Введите целые числа через пробел: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Ошибка чтения ввода.\n");
            break;
        }

        Deque dq;
        deque_init(&dq);

        if (!deque_fill_from_string(&dq, input)) {
            printf("Некорректный ввод! Введите хотя бы одно целое число через пробел.\n");
            deque_free(&dq);
            continue;
        }

        print_deque("Исходный ряд: ", &dq);

        if (!file_write_deque(filename, &dq, "w")) {
            fprintf(stderr, "Ошибка записи исходного ряда в файл '%s'.\n", filename);
            deque_free(&dq);
            continue;
        }

        deque_bubble_sort(&dq);

        if (!file_write_deque(filename, &dq, "a")) {
            fprintf(stderr, "Ошибка записи отсортированного ряда в файл '%s'.\n", filename);
            deque_free(&dq);
            continue;
        }

        print_deque("Отсортированный ряд (Пузырек): ", &dq);
        printf("Результаты сохранены в файл '%s'.\n", filename);

        deque_free(&dq);
    } while (ask_repeat());

    printf("Работа программы завершена.\n");
    return 0;
}