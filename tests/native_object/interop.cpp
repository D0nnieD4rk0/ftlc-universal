#include "interop.h"

#include <atomic>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>

static thread_local int offset = 1;

extern "C" int interop_scalar(int value) {
    return value + offset++;
}

extern "C" int *interop_pointer(int *value) {
    *value += offset;
    return value;
}

extern "C" int interop_describe(const interop_descriptor *descriptor) {
    return descriptor->version * 10 + descriptor->slots;
}

static std::atomic<int> detached_status{0};

static void *interop_worker(void *detached) {
    const bool tls_ok = offset == 1 && interop_scalar(41) == 42 && offset == 2;
    if (detached) detached_status.store(tls_ok ? 1 : -1);
    return tls_ok ? &detached_status : nullptr;
}

static int interop_pthreads() {
    alarm(20);
    for (int i = 0; i < 16; ++i) {
        pthread_t detached;
        detached_status.store(0);
        if (pthread_create(&detached, nullptr, interop_worker, &detached_status) != 0 ||
            pthread_detach(detached) != 0) return 5;
        for (int spin = 0; spin < 1000000 && detached_status.load() == 0; ++spin) sched_yield();
        if (detached_status.load() != 1) return 6;

        pthread_t joined;
        void *result = nullptr;
        if (pthread_create(&joined, nullptr, interop_worker, nullptr) != 0 ||
            pthread_join(joined, &result) != 0 || result != &detached_status || offset != 3) return 7;
    }
    alarm(0);
    return 0;
}

int main() {
    const interop_callbacks callbacks{interop_scalar, interop_pointer};
    int value = 10;
    if (interop_shared(&callbacks, &value) != 123 || value != 12 || offset != 2) return 1;
    value = 10;
    if (interop_thread(&callbacks, &value) != 123 || value != 12 || offset != 2) return 2;
    value = 10;
    if (interop_shared(&callbacks, &value) != 225 || value != 13 || offset != 3) return 3;
    if (interop_direct(&interop_interface, interop_describe) != 42) return 4;
    return interop_pthreads();
}
