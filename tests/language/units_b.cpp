#include "units.hpp"
#define CHECK(c) do { if (!(c)) return 1000 + __LINE__; } while (0)

namespace {
struct Local {};
template <class T> struct Wrap {};
}
template <> inline constexpr int trait<Local> = 2;
template <class T> inline constexpr int trait<Wrap<T>> = 5;
template <class T> struct Kind<Wrap<T>> { static constexpr int value = 4; };

// These would be ambiguous or hidden if app::base were visible here.
namespace other {
struct Command { int a, b; };
struct Byte { int a, b; };
struct Value { int v = 0; };
inline constexpr Value low, limit;
template <class T> concept Accepted = false;
}
namespace app::base::inner {
namespace { using namespace ::other; }
int sum() {
    wire::Reply reply;
    return reply.code;
}
}

inline int description(const Item& i) { return i.a; }

int unit_b() {
    CHECK(Described<Item>);
    CHECK(describe<Local>() == 20);
    CHECK(describe<Wrap<int>>() == 54);
    CHECK(app::base::inner::sum() == 4);
    return 0;
}
