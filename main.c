#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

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
            printf("Режим чтения из файла: %s (будет реализован на Этапе 3)\n", argv[2]);
            return 0;
        }
        fprintf(stderr, "Использование:\n");
        fprintf(stderr, "  %s                 - интерактивный режим\n", argv[0]);
        fprintf(stderr, "  %s --file <имя>    - вывод рядов из файла\n", argv[0]);
        return 1;
    }

    do {
        printf("\n--- Интерактивный режим (Вариант 3: Дек) ---\n");
        printf("Каркас программы запущен.\n");
    } while (ask_repeat());

    printf("Работа программы завершена.\n");
    return 0;
}
