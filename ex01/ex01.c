/*
 * Problema 1
 * Un program care creeaza doua sau mai multe procese fiu.
 * Compilare: gcc -Wall ex01.c -o ex01
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    const int nr_fii = 3;

    for (int i = 0; i < nr_fii; i++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("Eroare la fork");
            return 1;
        }

        if (pid == 0)
        {
            printf("Proces fiu #%d: PID = %d, PPID = %d\n", i + 1, getpid(), getppid());
            fflush(stdout);
            _exit(0);
        }
    }

    for (int i = 0; i < nr_fii; i++)
    {
        int status;
        pid_t wpid = wait(&status);
        if (wpid > 0)
        {
            printf("Parinte (PID = %d): a asteptat fiul cu PID = %d\n", getpid(), wpid);
        }
    }

    return 0;
}
