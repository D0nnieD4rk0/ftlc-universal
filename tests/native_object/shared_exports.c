#define _GNU_SOURCE
#include <stdio.h>
#define API __attribute__((visibility("default")))
#define HID __attribute__((visibility("hidden")))
typedef struct { const char *name; int version; int (*run)(int); } plugin;
static int run(int x) { return x + 100; }
API const plugin descriptor = { "demo", 3, run };
API plugin writable = { "rw", 4, run };
int shown = 5, zeroed[4];
HID int hidden_var = 6;
static int secret = 7;
HID int hidden_fn(void) { return secret + hidden_var; }
API int api_fn(void);
int api_fn(void) { return hidden_fn() + shown + zeroed[2] + writable.version; }
int plain_fn(void) { return RENAME_EXCHANGE; }
int *where(void) { return &shown; }

// Nothing calls these: the library must not need what they name.
void not_linked(void *);
void take(void (*)(void *));
static inline void unused_destroy(void *p) { not_linked(p); }
static inline void unused_list(void) { take(unused_destroy); }
static inline void unused_queue(void) { take(unused_destroy); }

int real(int x) { return x + 1; }
int other(int x) __attribute__((alias("real")));
static int impl(void) { return 3; }
int pub(void) __attribute__((alias("impl")));
extern int same_data __attribute__((alias("shown")));
#pragma GCC visibility push(hidden)
int pragma_hidden(void) { return 1; }
#pragma GCC visibility pop
extern int external_inline(int);
inline int external_inline(int x) { return x; }
