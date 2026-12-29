static int markers[7];

#define TLS_CASE(name, storage) \
    static storage volatile int name##_initialized = 17, name##_zero; \
    static storage int *volatile name##_pointer = &markers[0], *volatile name##_null; \
    static int name(int before, int after) { \
        int ok = name##_initialized == 17 + before && name##_zero == before && \
            name##_pointer == &markers[before] && name##_null == (before ? &markers[3 + before] : 0); \
        name##_initialized = 17 + after; \
        name##_zero = after; \
        name##_pointer = &markers[after]; \
        name##_null = after ? &markers[3 + after] : 0; \
        return ok; \
    }

#ifdef __cplusplus
TLS_CASE(cxx_tls, thread_local)
extern "C" {
#else
TLS_CASE(gnu_tls, __thread)
TLS_CASE(c_tls, _Thread_local)
#endif

int tls_host(int (*step)(int, int));

static int tls_step(int before, int after) {
#ifdef __cplusplus
    return cxx_tls(before, after);
#else
    return gnu_tls(before, after) & c_tls(before, after);
#endif
}

#ifdef __cplusplus
}
#endif

int main(void) {
    if (!tls_step(0, 1)) return 1;
    if (!tls_host(tls_step)) return 2;
    if (!tls_step(3, 3)) return 3;
    return 0;
}
