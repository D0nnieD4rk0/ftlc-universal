// Each unit keeps its own names: built with units_b.cpp, in both orders.
#include "units.hpp"
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

namespace app::wire { int serve() { return 1; } }

namespace {
struct Local {};
template <class T> struct Wrap {};
}
template <> inline constexpr int trait<Local> = 1;
template <class T> inline constexpr int trait<Wrap<T>> = 3;
template <class T> struct Kind<Wrap<T>> { static constexpr int value = 1; };

Step State<Ready>::next() && { return State<Done>{}; }
Step State<Done>::next() && { return State<Ready>{}; }

int main() {
    CHECK(describe<Local>() == 10);
    CHECK(describe<Wrap<int>>() == 31);
    CHECK(describe<char>() == 90 && describe<int>() == 0);
    app::base::Command c = app::base::low;
    CHECK(c == 3 && app::base::limit == 7 && app::base::Accepted<int>);

    CHECK(!Described<Item>);

    Step s;
    s = std::visit([](auto&& state) { return std::move(state).next(); }, std::move(s));
    CHECK(s.index() == 1 && std::holds_alternative<State<Done>>(s));
    return unit_b();
}
