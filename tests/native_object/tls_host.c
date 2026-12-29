#define _POSIX_C_SOURCE 200809L
#include <pthread.h>

struct tls_job {
    pthread_barrier_t phase;
    int (*step)(int, int);
    int ok;
};

static void *tls_worker(void *arg) {
    struct tls_job *job = arg;
    job->ok = job->step(0, 2);
    pthread_barrier_wait(&job->phase);
    pthread_barrier_wait(&job->phase);
    job->ok &= job->step(2, 0);
    return 0;
}

int tls_host(int (*step)(int, int)) {
    struct tls_job job;
    pthread_t thread;
    job.step = step;
    if (pthread_barrier_init(&job.phase, 0, 2) != 0) return 0;
    if (pthread_create(&thread, 0, tls_worker, &job) != 0) {
        pthread_barrier_destroy(&job.phase);
        return 0;
    }
    pthread_barrier_wait(&job.phase);
    int ok = step(1, 3);
    pthread_barrier_wait(&job.phase);
    if (pthread_join(thread, 0) != 0) return 0;
    return pthread_barrier_destroy(&job.phase) == 0 && ok && job.ok;
}
