#include <pthread.h>
#ifdef HOST
#include <dlfcn.h>
#include <semaphore.h>
#include <stdio.h>
static void (*use[2])(int*);
static int counts[2], here;
static sem_t used, closed;
static void* worker(void* arg) {
  long i = (long)arg;
  use[i](&counts[i]);
  sem_post(&used);
  sem_wait(&closed);
  return 0;
}
int main(int argc, char** argv) {
  void* lib = argc == 2 ? dlopen(argv[1], RTLD_NOW) : 0;
  if (!lib) return 1;
  use[0] = (void (*)(int*))dlsym(lib, "use_local");
  use[1] = (void (*)(int*))dlsym(lib, "use_key");
  pthread_t thread[2];
  sem_init(&used, 0, 0), sem_init(&closed, 0, 0);
  for (long i = 0; i < 2; i++) {
    use[i](&here);
    if (pthread_create(&thread[i], 0, worker, (void*)i)) return 2;
    sem_wait(&used);
  }
  if (counts[0] || counts[1] || dlclose(lib)) return 3;
  for (int i = 0; i < 2; i++) sem_post(&closed);
  for (int i = 0; i < 2; i++) pthread_join(thread[i], 0);
  if (counts[0] != 1 || counts[1] != 1 || here) {
    fprintf(stderr, "host_thread_exit: thread_local %d, key %d, main %d\n", counts[0], counts[1], here);
    return 4;
  }
  return 0;
}
#else
static pthread_key_t key;
static void drop(void* count) { ++*(int*)count; }
__attribute__((constructor)) static void make() { pthread_key_create(&key, drop); }
struct Mark {
  int* count;
  ~Mark() { ++*count; }
};
extern "C" void use_local(int* count) { static thread_local Mark mark{count}; }
extern "C" void use_key(int* count) { pthread_setspecific(key, count); }
#endif
