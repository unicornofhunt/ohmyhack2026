#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

int main(void)
{
    pid_t child = fork();

    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        char *const args[] = {"date", NULL};
        execve("/bin/date", args, environ); // /bin/date
        perror("execve");
        _exit(1);
    }

    if (waitpid(child, NULL, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    printf("Parent reaped the child.\n");
    return 0;
}
