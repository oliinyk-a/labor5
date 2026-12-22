#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <limits.h>

void print_help(const char *prog_name) {
    printf("Використання: %s [-L | -P] [ОПЦІЇ]\n", prog_name);
    printf("Виводити ім'я поточної робочої директорії.\n\n");
    printf("  -L          Вивести логічний шлях (з $PWD, враховуючи символічні лінки)\n");
    printf("  -P          Вивести фізичний шлях (розкриваючи всі символічні лінки)\n");
    printf("  --help      Показати цю допомогу та завершити роботу\n");
    printf("  --version   Показати версію утиліти\n");
    printf("  --author    Показати ім'я та прізвище розробника\n");
}

int main(int argc, char *argv[]) {
    int physical = 0; // За замовчуванням -L (логічний шлях)
    int opt;

    static struct option long_options[] = {
        {"help",    no_argument, 0, 'h'},
        {"version", no_argument, 0, 'v'},
        {"author",  no_argument, 0, 'a'},
        {0, 0, 0, 0}
    };

    while ((opt = getopt_long(argc, argv, "LP", long_options, NULL)) != -1) {
        switch (opt) {
            case 'L':
                physical = 0;
                break;
            case 'P':
                physical = 1;
                break;
            case 'h':
                print_help(argv[0]);
                return 0;
            case 'v':
                printf("pwd_c версія 1.0.0\n");
                return 0;
            case 'a':
                printf("Розробник: Олійник Андрій\n");
                return 0;
            default:
                fprintf(stderr, "Спробуйте '%s --help' для додаткової інформації.\n", argv[0]);
                return 1;
        }
    }

    if (physical) {
        char *real_path = realpath(".", NULL);
        if (real_path != NULL) {
            printf("%s\n", real_path);
            free(real_path);
        } else {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                printf("%s\n", cwd);
            } else {
                perror("pwd_79_14");
                return 1;
            }
        }
    } else {
        char *env_pwd = getenv("PWD");
        if (env_pwd != NULL) {
            printf("%s\n", env_pwd);
        } else {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                printf("%s\n", cwd);
            } else {
                perror("pwd_79_14");
                return 1;
            }
        }
    }

    return 0;
}
