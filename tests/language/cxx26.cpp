// Language and library cases found by compiling a large C++26 program.
#include <algorithm>
#include <concepts>
#include <filesystem>
#include <functional>
#include <regex>
#include <string>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

namespace outer { namespace inner { struct Value { int v = 7; }; } }
namespace app {
namespace outer { struct Other {}; }
namespace alias = ::outer::inner;
namespace whole = ::outer;
int value() { return alias::Value{}.v + whole::inner::Value{}.v; }
}

struct Any { template <class T> constexpr operator T() const noexcept; };
template <class T, class... A> constexpr bool braces = requires { T{A{}...}; };
struct Text { std::string s; };
struct ToText { operator Text() const { return {"base"}; } };
struct Derived : Text { int k; };
static_assert(braces<Derived, Any, Any> && braces<Derived, Any> && !braces<Derived, Any, Any, Any>);

template <class T> concept decomposes = requires { __builtin_structured_binding_size(T); };
template <class T> constexpr int fields = [] {
    if constexpr (decomposes<T>) return int(__builtin_structured_binding_size(T));
    else return -1;
}();
struct Plain { int a; double b; char c; };
struct Empty {};
struct More : Plain { int d; };
struct Same : Plain {};
struct Bits { int a : 3; int : 2; int b : 4; };
struct Nested { int a; union { int b; float c; }; };
class Hidden { int a; public: int b; };
struct Private : private Plain {};
struct Left : Plain {};
struct Right : Plain {};
struct Diamond : Left, Right {};
union Either { int a; float b; };
struct Pairish { int a; explicit operator bool() const { return a > 0; } template <std::size_t I> int get() const { return a + int(I); } };
template <> struct std::tuple_size<Pairish> : std::integral_constant<std::size_t, 2> {};
template <std::size_t I> struct std::tuple_element<I, Pairish> { using type = int; };
static_assert(fields<Plain> == 3 && fields<const Plain> == 3 && fields<Empty> == 0 && fields<Same> == 3 && fields<Bits> == 2);
static_assert(fields<More> == -1 && fields<Nested> == -1 && fields<Hidden> == -1 && fields<Private> == -1);
static_assert(fields<Diamond> == -1 && fields<Either> == -1 && fields<int> == -1 && fields<Plain&> == -1 && fields<int[]> == -1);
static_assert(fields<int[4]> == 4 && fields<Pairish> == 2 && fields<std::tuple<int, char>> == 2 && fields<std::pair<int, int>> == 2);
static_assert(fields<std::array<int, 7>> == 7 && fields<std::string> == -1 && fields<std::vector<int>> == -1);
#if !__has_builtin(__builtin_structured_binding_size) || __cpp_structured_bindings < 202411L
#error structured binding packs must be advertised
#endif

struct NoCopy { NoCopy() = default; NoCopy(const NoCopy&) = delete; };
template <class F> concept captureless = std::is_empty_v<F> && std::default_initializable<F>;
template <class F> auto run(F f, std::vector<std::string>& v) {
    static_assert(captureless<F>);
    if constexpr (std::invocable<F&, const NoCopy&, std::vector<std::string>&>) return f(NoCopy{}, v);
    else return f(v);
}
struct Box {
    std::vector<std::string> items{"a", "b"};
    auto drain() { return run([](auto& v) { return std::exchange(v, {}); }, items); }
    void drop_a() {
        run([](std::vector<std::string>& v) {
            std::string id = "a";
            std::erase_if(v, [&](const auto& s) { return s == id; });
        }, items);
    }
};

struct InVariant { std::filesystem::path path; };
using Endpoint = std::variant<InVariant, int>;
static_assert(std::movable<std::filesystem::path> && std::copyable<std::filesystem::path>);
long length(const std::filesystem::path& p) { return long(p.string().size()); }

struct Result { int v; bool ok; explicit operator bool() const { return ok; } };
struct Kind { int k, extra; operator int() const { return k; } };
constexpr int conditional(int n) {
    if (auto [v, ok] = Result{n, n > 2}) return v;
    else return -v;
}


// Concrete aliases inside an alias template are computed, not kept as patterns.
template <class... T> struct List {};
template <class M, class R> struct Command {};
template <class L> struct Sorted;
template <class... T> struct Sorted<List<T...>> { using type = List<T...>; };
template <class A, class B> struct Joined;
template <class... A, class... B> struct Joined<List<A...>, List<B...>> { using type = List<A..., B...>; };
template <class A> using Twice = typename Sorted<typename Joined<A, A>::type>::type;
template <class M> using Message = Command<M, Twice<List<char>>>;
template <class M> int message_size(const Message<M>&) { return sizeof(M); }

// Redeclaring a function whose deduced return type is a class, next to a template.
template <class T> struct Tagged;
template <class T> int parts(const Tagged<T>&);
struct Untagged { int a; };
auto parts(const Untagged& p) { return std::make_tuple(p.a, std::string("x")); }
auto parts(const Untagged& p);

template <class F> auto call(F f) { return f(2); }
struct Defaults {
    int m = 5;
    int direct = call([&](auto b) { return m + b; });
    int nested = [this] { return call([&](auto b) { return m * b; }); }();
};

struct Tuple {
    int a, b;
    template <int I> int get() const { return I ? b : a; }
    operator int() const { return a; }
};
template <> struct std::tuple_size<Tuple> : std::integral_constant<int, 2> {};
template <int I> struct std::tuple_element<I, Tuple> { using type = int; };

int main() {
    CHECK(app::value() == 14);
    Defaults defaults;
    CHECK(defaults.direct == 7 && defaults.nested == 10);

    Derived d{ToText{}, 3};
    CHECK(d.s == "base" && d.k == 3);

    Box box;
    box.drop_a();
    CHECK(box.items.size() == 1);
    CHECK(box.drain().size() == 1 && box.items.empty());

    std::vector<std::filesystem::path> paths{"a", "ccc", "bb"};
    std::ranges::sort(paths, std::greater{}, length);
    CHECK(paths[0] == "ccc" && paths[2] == "a");

    CHECK(conditional(3) == 3 && conditional(1) == -1);
    int sum = 0;
    for (int i = 0; auto [v, ok] = Result{i, i < 4}; ++i) sum += v;
    for (int i = 3; auto [v, ok] = Result{i, i > 0};) sum += v, --i;
    CHECK(sum == 12);
    if (int q = 2; auto [a, b] = Pairish{q}) CHECK(a == 2 && b == 3);
    else return __LINE__;
    switch (auto [k, extra] = Kind{2, 7}) {
    case 2: CHECK(extra == 7); break;
    default: return __LINE__;
    }

    switch (auto [a, b] = Tuple{3, 7}) {
    case 3: CHECK(a == 3 && b == 7); break;
    default: return __LINE__;
    }

    CHECK(message_size(Message<int>{}) == 4);
    CHECK(std::get<0>(parts(Untagged{6})) == 6);

    std::smatch posix;
    std::string word = "abcd";
    CHECK(std::regex_search(word, posix, std::regex("ab|abcd", std::regex::extended)) && posix.length() == 4);
    CHECK(std::regex_match("aab", std::regex("\\(a\\)\\1b", std::regex::basic)));
    CHECK(std::regex_search("read", std::regex("write\nread", std::regex::egrep)));
    CHECK(std::regex_match("a\tb", std::regex("a\\tb", std::regex::awk)));
    CHECK(std::regex_search(L"\u4e2dbb", std::wregex(L"\u4e2db{2}$", std::regex::extended)));
    bool rejected = false;
    try { std::regex bad("a(", std::regex::extended); } catch (const std::regex_error&) { rejected = true; }
    CHECK(rejected);

    std::wsmatch m;
    std::wstring text = L"caf\u00e9 \u4e2d\u6587-\u4e2d\u6587";
    CHECK(std::regex_search(text, m, std::wregex(L"(\u4e2d.)-\\1")) && m.position(0) == 5 && m[1].str() == L"\u4e2d\u6587");
    CHECK(std::regex_replace(text, std::wregex(L"[^a-z -]"), L"_") == L"caf_ __-__");
    CHECK(!std::regex_match(text, std::wregex(L"\\w+")));
    return 0;
}
