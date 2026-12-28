#include "interop.h"
#include <pthread.h>

struct interop_job {
    const struct interop_callbacks *callbacks;
    int *value;
    int result;
};

static void *interop_invoke(void *arg) {
    struct interop_job *job = arg;
    job->result = interop_shared(job->callbacks, job->value);
    return 0;
}

int interop_thread(const struct interop_callbacks *callbacks, int *value) {
    struct interop_job job = {callbacks, value, -1};
    pthread_t thread;
    if (pthread_create(&thread, 0, interop_invoke, &job) != 0) return -2;
    if (pthread_join(thread, 0) != 0) return -3;
    return job.result;
}
