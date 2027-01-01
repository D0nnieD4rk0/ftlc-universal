#pragma once
#include <tuple>
#include <utility>
#include <variant>

template <class T> inline constexpr int trait = 0;
template <class T> struct Kind { static constexpr int value = 0; };
template <> inline constexpr int trait<char> = 9;
template <class T> int describe() { return trait<T> * 10 + Kind<T>::value; }

namespace app::base {
using Command = long;
typedef char Byte;
enum Level { low = 3 };
inline constexpr int limit = 7;
template <class T> concept Accepted = true;
}

// Only units_b.cpp describes Item.
struct Item { int a; };
template <class T> concept Described = requires(const T& t) { description(t); };

namespace wire { struct Reply { int code = 4; }; }

// A library type named before the classes among its arguments are defined.
template <class Tag> class State;
struct Ready {};
struct Done {};
using Step = std::variant<State<Ready>, State<Done>>;
namespace detail { Step advance(int); }
template <> class State<Ready> {
  public:
    Step next() &&;
    long data[14]{};
    friend Step detail::advance(int);
};
template <> class State<Done> {
  public:
    Step next() &&;
    long data[14]{};
};
static_assert(sizeof(Step) == 120);

int unit_b();
