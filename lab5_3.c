#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#define CONFIG_FILE "config.txt"

char logLevel[64] = "info";
int logInterval = 5;
volatile sig_atomic_t reload_flag = 0;

void loadConfig(void) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (!file) {
        perror("Не вдалося відкрити config.txt");
        return;
    }

    if (fscanf(file, "%63s %d", logLevel, &logInterval) != 2) {
        fprintf(stderr, "Помилка читання config.txt\n");
    } else {
        if (logInterval < 1) {
            logInterval = 1;
        }
        printf("[CONFIG LOADED] logLevel: \"%s\", logInterval: %d\n", logLevel, logInterval);
        fflush(stdout);
    }

    fclose(file);
}

void handle_sigusr1(int sig) {
    (void)sig;
    reload_flag = 1;
}

int main(void) {
    pid_t pid = getpid();

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    loadConfig();

    printf("PID процесу: %d\n", pid);
    printf("Команда для перезавантаження конфігурації:\n");
    printf("kill -USR1 %d\n", pid);
    fflush(stdout);

    while (1) {
        if (reload_flag) {
            reload_flag = 0;
            loadConfig();
        }
        printf("[%s] Повідомлення системи (інтервал %d сек)...\n", logLevel, logInterval);
        fflush(stdout);
        sleep(logInterval);
    }

    return 0;
}
