/*
 * Problema 2
 * Doi fii: unul se termina cu exit, celalalt e oprit cu kill (SIGQUIT sau SIGINT).
 * Parintele asteapta fiecare fiu si foloseste interpret_stare() din lucrare.
 * Compilare: gcc -Wall ex02.c -o ex02
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

/* interpret_stare() din lucrare, pag. 109-110 */

int main(void)
{
    void interpret_stare(int status)
{
    if (WIFEXITED(status))
    {
        printf("Procesul s-a terminat normal cu codul %d\n", WEXITSTATUS(status));
    }
    else if (WIFSIGNALED(status))
    {
        printf("Procesul a fost oprit de semnalul %d (%s)\n",
               WTERMSIG(status), strsignal(WTERMSIG(status)));
    }
    else if (WIFSTOPPED(status))
    {
        printf("Procesul a fost oprit temporar de semnalul %d\n", WSTOPSIG(status));
    }
    else
    {
        printf("Stare necunoscuta (%d)\n", status);
    }
}

    return 0;
}
