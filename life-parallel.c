#include "life.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void *single_thread(void *thread);
void sim_serial(LifeBoard *state, int steps);

typedef struct DataThreadStore {
    int start;
    int end;
    int steps;
    int thread_n;
    int threads;
    pthread_barrier_t *barrier;
    pthread_mutex_t *lock;
    LifeBoard *state;
    LifeBoard *next_state;
} pro_life;

void sim_serial(LifeBoard *state, int steps) {
    LifeBoard *next_state = LB_new(state->width, state->height);

    for (int step = 0; step < steps; step += 1) {

        for (int y = 1; y < state->height - 1; y += 1) {
            for (int x = 1; x < state->width - 1; x += 1) {

                int live_in_window = 0;
                for (int y_offset = -1; y_offset <= 1; y_offset += 1)
                    for (int x_offset = -1; x_offset <= 1; x_offset += 1)
                        if (LB_get(state, x + x_offset, y + y_offset))
                            live_in_window += 1;

                LB_set(next_state, x, y,
                    live_in_window == 3 ||
                    (live_in_window == 4 && LB_get(state, x, y))
                );
            }
        }

        LB_swap(state, next_state);
    }
    LB_del(next_state);
}
void simulate_life_parallel(int threads, LifeBoard *state, int steps) {
    if (threads == 1) {
       sim_serial(state, steps);
       return;
    }

    pthread_t *thread = (pthread_t *)malloc(sizeof(pthread_t)*threads);    
    pro_life *life_arr = (pro_life *)malloc(sizeof(pro_life)*threads);
    pthread_barrier_t *barrier = (pthread_barrier_t *)malloc(sizeof(pthread_barrier_t));
    pthread_mutex_t *lock = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));

    LifeBoard *next_state = (LifeBoard *)malloc(sizeof(state));
    next_state = LB_new(state->width, state->height);

    pthread_mutex_init(lock, NULL);
    pthread_barrier_init(barrier, NULL, threads);
    int block_size = (state->width)*(state->height);
    //printf("Block Size: %d\n", block_size);
    block_size = block_size/threads;

    for (int i = 0; i < threads; i += 1) {
        life_arr[i].start = i*block_size;
        
        if (i == threads - 1) {
            life_arr[i].end = (state->width)*(state->height);
        }
        else {
            life_arr[i].end = (i+1)*block_size;
        }
        
        life_arr[i].next_state = next_state;
        life_arr[i].state = state;
        life_arr[i].lock = lock;
        life_arr[i].barrier = barrier;
        life_arr[i].steps = steps;
        life_arr[i].thread_n = i;
        life_arr[i].threads = threads;
        pthread_create(&thread[i], NULL, single_thread, &life_arr[i]);
    }

   for (int i = 0; i < threads; i += 1) {
       pthread_join(thread[i], NULL);
   }

   LB_del(next_state);
   pthread_mutex_destroy(lock);
   pthread_barrier_destroy(barrier);
   free(barrier);
   free(lock);
   free(thread);
   free(life_arr);
}

void *single_thread(void *thread) {
    pro_life *t = (pro_life *)thread;
    //int k = t->threads; 
    //int j = t->thread_n;
    //int l = t->steps;
    int w = t->next_state->width;
    int h = t->next_state->height;
    int s = t->start;
    int e = t->end;
    //printf("%d: %d -> %d\n", t->thread_n, t->start, t->end);
    for (int i = 0; i < t->steps; i++) {
        for (int a = s; a < e; a += 1) {    
                int live_in_window = 0;
                int x = a%w;
                int y = a/w;
            if (!(x == 0 || x == w - 1 || y == 0 || y == h - 1)) { 
                for (int y_offset = -1; y_offset <= 1; y_offset += 1)
                    for (int x_offset = -1; x_offset <= 1; x_offset += 1)
                        if (LB_get(t->state, x + x_offset, y + y_offset))
                            live_in_window += 1;

                LB_set(t->next_state, x, y,
                    live_in_window == 3 ||
                    (live_in_window == 4 && LB_get(t->state, x, y))
                );
            }
        }
       pthread_barrier_wait(t->barrier);        
        if (t->thread_n == 0) {
            pthread_mutex_lock(t->lock);
            LB_swap(t->state, t->next_state);
    //        t->next_state = LB_new(w, h);
            pthread_mutex_unlock(t->lock);
        }
       pthread_barrier_wait(t->barrier);
    }
    return 0;
}
