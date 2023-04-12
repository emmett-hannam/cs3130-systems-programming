#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

char *getoutput(const char *command);
char *parallelgetoutput(int count, const char **argv_base);
/*
int main() {
    printf("Hi!\n");
    printf("Text: [[[%s]]]\n", 
        getoutput("echo 1 2 3; sleep 2; echo 5 5"));
    printf("Bye!\n");

    const char *argv_base[] = {
        "/bin/echo", "running", NULL
    };
    const char *output = parallelgetoutput(2, argv_base);

    printf("Text: [%s]\n", output);
}*/

char *getoutput(const char *command) {
    int pipe_fds[2];
    pipe(pipe_fds);
     
    pid_t c_pid = fork();

    if (c_pid > 0) {
        close(pipe_fds[1]);
        FILE *files = fdopen(pipe_fds[0], "r");
        size_t size = 1;
        char *ligma = malloc(1);
        getdelim(&ligma, &size, '\0', files);
        close(pipe_fds[0]);
        waitpid(c_pid, NULL, 0);
        return ligma;
    }
    else if (c_pid == 0) {
        dup2(pipe_fds[1], STDOUT_FILENO);
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        execl("/bin/sh", "sh", "-c", command, (char *) NULL);
        perror("execl");
    }
    else {
        exit(-1);
    }
}

char *parallelgetoutput(int count, const char **argv_base) {
    int pipe_fds[2];
    pipe(pipe_fds);   
    pid_t pid_ar[count];

    int h = 0;
    while(argv_base[h] != NULL) { h++; }
     
    for (int i = 0; i < count; i++) {      
        char w[100];
        sprintf(w, "%d", i);
        char **argv = malloc((h+2)*sizeof(void*));
        for (int j = 0; j < h; j++) {
           argv[j] = malloc((strlen(argv_base[j]) + 1)*sizeof(char));
           strcpy(argv[j], argv_base[j]);
        }
        argv[h] = malloc(300);
        sprintf(argv[h], "%d", i);
        argv[h + 1] = NULL;
        pid_ar[i] = fork();
        if (pid_ar[i] == 0) {
            dup2(pipe_fds[1], STDOUT_FILENO);
            close(pipe_fds[0]);
            close(pipe_fds[1]);
            execv(argv_base[0], argv);
        }
    }

    close(pipe_fds[1]);
    FILE *files = fdopen(pipe_fds[0], "r");
    size_t size = 1;
    char *ligma = malloc(1);
    getdelim(&ligma, &size, '\0', files);
    close(pipe_fds[0]);
    for (int i = 0; i < count; i++) {
        waitpid(pid_ar[i], NULL, 0);
    }
    return ligma;
}

