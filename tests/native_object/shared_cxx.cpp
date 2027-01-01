#include <atomic>
#include <cstdio>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
struct Base { virtual ~Base() = default; virtual int f(int) const = 0; };
struct Times : Base { int k; explicit Times(int n) : k(n) {} int f(int x) const override { return k * x; } };
struct Counter { std::atomic<int> n{0}; int* out = nullptr; Counter() { n = 5; } ~Counter() { if (out) *out = 1000 + n; } };
static Counter counter;
static std::map<std::string, int> names{{"one", 1}, {"two", 2}};
static thread_local std::string mine = "fresh";
static thread_local int depth;
using op = int (*)(int);
static int plus_one(int x) { return x + 1; }
static std::vector<op> ops{plus_one, [](int x) { return x * 10; }};
extern "C" {
void watch(int* out) { counter.out = out; }
int lookup(const char* s) { try { return names.at(s); } catch (const std::out_of_range&) { return -1; } }
int virt(int k, int x) { std::unique_ptr<Base> b = std::make_unique<Times>(k); return b->f(x); }
int through(op f, int x) { std::function<int(int)> g = f; int r = 0; for (op o : ops) r += o(g(x)); return r; }
op nth(int k) { return ops[k]; }
int nested(op f, int x) { try { if (x < 0) throw std::runtime_error("neg"); return f(x); } catch (const std::exception& e) { return int(std::string(e.what()).size()); } }
int workers(int n) {
  std::vector<std::thread> ts; std::mutex m; int sum = 0;
  for (int i = 0; i < n; ++i) ts.emplace_back([&, i] { mine += std::to_string(i); depth += i; std::lock_guard l(m); sum += depth + int(mine.size()); ++counter.n; });
  for (auto& t : ts) t.join();
  return sum;
}
const char* tls_text(const char* add) { mine += add; return mine.c_str(); }
void say(const char* s) { std::printf("%s\n", s); std::fflush(stdout); }
}
