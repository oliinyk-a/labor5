#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <execinfo.h>
#include <string.h>

#define MAX_FRAMES 64

void handle_sigquit(int sig) {
    (void)sig;
    const char *msg = "\nStack Trace (SIGQUIT):\n";
    write(STDERR_FILENO, msg, strlen(msg));

    void *buffer[MAX_FRAMES];
    int nptrs = backtrace(buffer, MAX_FRAMES);
    backtrace_symbols_fd(buffer, nptrs, STDERR_FILENO);

    _exit(0);
}

int main(void) {
    pid_t pid = getpid();

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_sigquit;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("Програму запущено. PID процесу: %d\n", pid);
    printf("Команда для надсилання сигналу з іншого терміналу:\n");
    printf("kill -3 %d\n", pid);
    printf("Очікування сигналу... (Натисніть Ctrl+\\ у цьому терміналі для перевірки)\n");

    while (1) {
        sleep(1);
    }

    return 0;
}
