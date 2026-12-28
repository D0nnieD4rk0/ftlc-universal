#include "interop.h"

const struct interop_descriptor interop_interface = {4, 2};
static _Thread_local int calls;

int interop_direct(const struct interop_descriptor *descriptor,
                   int (*callback)(const struct interop_descriptor *)) {
    if (descriptor != &interop_interface) return -1;
    return callback(descriptor);
}

int interop_shared(const struct interop_callbacks *callbacks, int *value) {
    ++calls;
    int result = callbacks->scalar(*value);
    int *selected = callbacks->pointer(value);
    if (selected != value) return -1;
    return result + *selected + calls * 100;
}
