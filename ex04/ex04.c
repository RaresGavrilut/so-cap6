/*
 * Problema 4
 * execvp si execlp implementate ca subrutine care folosesc execl si execv.
 * Compilare: gcc -Wall ex04.c -o ex04
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdarg.h>

static int my_execvp(const char *file, char *const argv[])
{
    if (strchr(file, '/')) return execv(file, argv);

    char path[1024];
    const char *env = getenv("PATH");
    if (!env) env = "/bin:/usr/bin";
    snprintf(path, sizeof(path), "%s", env);

    char cale[1024];
    for (char *dir = strtok(path, ":"); dir; dir = strtok(NULL, ":"))
    {
        snprintf(cale, sizeof(cale), "%s/%s", dir, file);
        execv(cale, argv);
    }
    return -1;
}

static int my_execlp(const char *file, const char *arg0, ...)
{
    const char *argv[64];
    int n = 0;
    va_list ap;
    va_start(ap, arg0);
    for (const char *a = arg0; a && n < 63; a = va_arg(ap, const char *))
        argv[n++] = a;
    va_end(ap);
    argv[n] = NULL;
    return my_execvp(file, (char *const *)argv);
}

int main(void)
{
    if (fork() == 0)
    {
        char *args[] = {"ls", "-l", NULL};
        my_execvp("ls", args);
        _exit(1);
    }
    wait(NULL);

    if (fork() == 0)
    {
        my_execlp("echo", "echo", "Test execlp", NULL);
        _exit(1);
    }
    wait(NULL);

    return 0;
}
