/*
 * Problema 3
 * Interpretor de comenzi: sort source destination | search text ext n.
 * Fiecare comanda e executata de un proces fiu.
 * Compilare: gcc -Wall ex03.c -o ex03
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(void)
{
    char linie[512];

    while (1)
    {
        printf("> ");
        fflush(stdout);

        if (!fgets(linie, sizeof(linie), stdin))
        {
            break;
        }

        linie[strcspn(linie, "\r\n")] = '\0';

        char *argv[32];
        int argc = 0;
        char *p = linie;

        while (*p != '\0' && argc < 31)
        {
            while (*p == ' ' || *p == '\t')
            {
                p++;
            }
            if (*p == '\0')
            {
                break;
            }
            argv[argc++] = p;
            while (*p != '\0' && *p != ' ' && *p != '\t')
            {
                p++;
            }
            if (*p != '\0')
            {
                *p = '\0';
                p++;
            }
        }
        argv[argc] = NULL;

        if (argc == 0)
        {
            continue;
        }

        if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "EXIT") == 0)
        {
            break;
        }

        if (strcmp(argv[0], "sort") == 0)
        {
            if (argc != 3)
            {
                printf("Utilizare: sort source destination\n");
                continue;
            }

            pid_t pid = fork();
            if (pid < 0)
            {
                perror("Eroare la fork");
                continue;
            }

            if (pid == 0)
            {
                char *cmd_argv[] = {"sort", argv[1], "-o", argv[2], NULL};
                execvp("sort", cmd_argv);
                perror("Eroare la execvp sort");
                _exit(1);
            }

            int status;
            if (waitpid(pid, &status, 0) > 0 && WIFEXITED(status) && WEXITSTATUS(status) != 0)
            {
                printf("Comanda sort a esuat cu codul %d\n", WEXITSTATUS(status));
            }
        }
        else if (strcmp(argv[0], "search") == 0)
        {
            if (argc != 4)
            {
                printf("Utilizare: search text ext n\n");
                continue;
            }

            pid_t pid = fork();
            if (pid < 0)
            {
                perror("Eroare la fork");
                continue;
            }

            if (pid == 0)
            {
                char pattern[256];
                snprintf(pattern, sizeof(pattern), "*.%s", argv[2]);
                char *cmd_argv[] = {"grep", "-rn", argv[1], "--include", pattern, argv[3], NULL};
                execvp("grep", cmd_argv);
                perror("Eroare la execvp search");
                _exit(1);
            }

            int status;
            if (waitpid(pid, &status, 0) > 0 && WIFEXITED(status) && WEXITSTATUS(status) > 1)
            {
                printf("Comanda search a esuat cu codul %d\n", WEXITSTATUS(status));
            }
        }
        else
        {
            printf("Comanda necunoscuta. Comenzi disponibile: sort source destination | search text ext n | exit\n");
        }
    }

    return 0;
}
