#define _XOPEN_SOURCE 700
#include "gettimings.h"
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <fcntl.h>

long long total_val;
int FIX_N, main_pid, cont;
struct timespec t, s;


int main(int argc, char* argv[]) {
        FIX_N = 10000;
        cont = 1;
        int temp_arg = atoi(argv[1]);

        if (argc == 2 && temp_arg != -1) {

                FILE *fptr = fopen("./timings.txt", "a");
                long double temp = decisions(temp_arg);
                printf("%.2Lf average nanoseconds for program: %d for %d cycles with \"overhead\" subtracted in each cycle\n", temp, temp_arg, FIX_N);
                fprintf(fptr, "%.2Lf average nanoseconds for program: %d for %d cycles with \"overhead\" subtracted in each cycle\n", temp, temp_arg, FIX_N);
                fclose(fptr);
        }
        else if ( temp_arg == -1 ) {
                other();
        }
}

long long quick_dif() {
        struct timespec a, b;
        clock_gettime(CLOCK_MONOTONIC, &a);
        clock_gettime(CLOCK_MONOTONIC, &b);

        return (b.tv_sec*1000000000 + b.tv_nsec) - (a.tv_sec*1000000000 + a.tv_nsec);
}

long double avg(long long v) {
        return ((long double)v)/FIX_N;
}

long double decisions(int decision) {
        total_val = 0;
        switch(decision) {
                case 1:
                loop_empty();
                break;

                case 2:
                loop_pid();
                break;

                case 3:
                loop_system();
                break;

                case 4:
                loop_sigself();
                break;

                case 5:
                loop_sigo();
                break;

        }
        return avg(total_val);
}

static void handler_func2(int signum) {
        if (signum == SIGINT) {
                cont = 0;
                exit(0);
        }
        else if (signum == SIGTERM) {
                cont = 0;
                exit(0);
        }
        else if (signum == SIGUSR2) {
                kill(main_pid, SIGUSR2);
        }
}

void other() {

        struct sigaction sa;

        sa.sa_handler = handler_func2;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;

        sigaction(SIGINT, &sa, NULL);
        sigaction(SIGTERM, &sa, NULL);
        sigaction(SIGUSR2, &sa, NULL);

        printf("Your PID: %d\n", getpid());
        printf("Input Other PID:\n");

        char* buffer = (char*)malloc(4096);

        fgets(buffer, sizeof buffer, stdin);

        main_pid = atoi(buffer);
        free(buffer);

        while (cont){sleep(1000);}
}

void loop_sigo() {
        struct sigaction sa;

        sa.sa_handler = handler_func;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;

        sigaction(SIGINT, &sa, NULL);
        sigaction(SIGTERM, &sa, NULL);
        sigaction(SIGUSR2, &sa, NULL);

        main_pid = getpid();

        printf("Your PID: %d\n", main_pid);
        printf("Input Other PID:\n");

        char* buffer = (char*)malloc(4096);
        fgets(buffer, 4096, stdin);
        int o_pid = atoi(buffer);
        free(buffer);

        for (int i = 0; i < FIX_N; i++) {
                sigself_func(o_pid);
                while(cont) {}
                cont = 1;
        }

        kill(o_pid, SIGTERM);
}

void loop_sigself() {
        struct sigaction sa;

        sa.sa_handler = handler_func;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;

        sigaction(SIGINT, &sa, NULL);
        sigaction(SIGTERM, &sa, NULL);
        sigaction(SIGUSR2, &sa, NULL);

        int t_pid = getpid();

        for (int i = 0; i < FIX_N; i++) {
                sigself_func(t_pid);
        }
}

void sigself_func(int t_pid) {
        clock_gettime(CLOCK_MONOTONIC, &t);
        kill(t_pid, SIGUSR2);
}

static void handler_func(int signum) {
        if (signum == SIGINT) {
                exit(0);
        }
        else if (signum == SIGTERM) {
                exit(0);
        }
        else if (signum == SIGUSR2) {
                clock_gettime(CLOCK_MONOTONIC, &s);
                cont = 0;
                total_val += (s.tv_sec*1000000000 + s.tv_nsec) - (t.tv_sec*1000000000 + t.tv_nsec);
                total_val -= quick_dif();
        }
}

void loop_system() {
        for (int i = 0; i < FIX_N; i++) {
                system_func();
        }
}

void system_func() {
        clock_gettime(CLOCK_MONOTONIC, &t);
        system("/bin/true");
        clock_gettime(CLOCK_MONOTONIC, &s);
        total_val += (s.tv_sec*1000000000 + s.tv_nsec) - (t.tv_sec*1000000000 + t.tv_nsec);
}

void loop_pid() {
        for (int i = 0; i < FIX_N; i++) {
                pid_func();
        }
}

void pid_func() {
        clock_gettime(CLOCK_MONOTONIC, &t);
        getpid();
        clock_gettime(CLOCK_MONOTONIC, &s);
        total_val += (s.tv_sec*1000000000 + s.tv_nsec) - (t.tv_sec*1000000000 + t.tv_nsec);
        total_val -= quick_dif();
}


void loop_empty() {
        for (int i = 0; i < FIX_N; i++) {
                empty();
                total_val -= quick_dif();
        }
}

void empty() {
        clock_gettime(CLOCK_MONOTONIC, &t);
        empty_func();
        clock_gettime(CLOCK_MONOTONIC, &s);

        total_val += (s.tv_sec*1000000000 + s.tv_nsec) - (t.tv_sec*1000000000 + t.tv_nsec);
}

void empty_func() {}
