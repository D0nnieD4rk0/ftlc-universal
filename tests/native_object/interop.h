#pragma once

#ifdef __cplusplus
extern "C" {
#endif

struct interop_callbacks {
    int (*scalar)(int);
    int *(*pointer)(int *);
};

struct interop_descriptor {
    int version;
    int slots;
};

extern const struct interop_descriptor interop_interface;

int interop_direct(const struct interop_descriptor *, int (*)(const struct interop_descriptor *));
int interop_shared(const struct interop_callbacks *, int *);
int interop_thread(const struct interop_callbacks *, int *);

#ifdef __cplusplus
}
#endif
