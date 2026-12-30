#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vvi = vector<vi>;
using vpi = vector<pi>;
using vll = vector<ll>;
using vvll = vector<vll>;
using vpll = vector<pll>;
template <class T> using min_heap = priority_queue<T, vector<T>, greater<T>>;

#define pb push_back
#define all(x) begin(x), end(x)
#define sz(x) int((x).size())

constexpr int MOD = 1'000'000'007;
constexpr int MOD998 = 998'244'353;
constexpr int INF = 1'000'000'000;              // INF + INF fits in int
constexpr ll LINF = 1'000'000'000'000'000'000;  // LINF + LINF fits in ll
constexpr pi DIR4[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
constexpr pi DIR8[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

// Set a to b if b is better; return whether a changed.
template <class T, class U> constexpr bool chmin(T& a, const U& b) { return b < a ? (a = b, true) : false; }
template <class T, class U> constexpr bool chmax(T& a, const U& b) { return a < b ? (a = b, true) : false; }
// Integer / truncates toward zero, so round explicitly when a or b can be negative.
constexpr ll floordiv(ll a, ll b) { return a / b - (a % b != 0 && (a < 0) != (b < 0)); }
constexpr ll ceildiv(ll a, ll b) { return a / b + (a % b != 0 && (a < 0) == (b < 0)); }

// ---------- input: size the container first, e.g. vi a(n); cin >> a; ----------
template <class A, class B> istream& operator>>(istream& is, pair<A, B>& p) { return is >> p.first >> p.second; }
template <class T> istream& operator>>(istream& is, vector<T>& v) {
    for (T& x : v) is >> x;
    return is;
}

void yn(bool ok) { cout << (ok ? "YES\n" : "NO\n"); }

struct SafeHash {
    size_t operator()(uint64_t x) const {
        static const uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
        x += seed + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(const string& s) const {
        uint64_t h = s.size();
        for (char c : s) h = (*this)(h + c);
        return h;
    }
    template <class A, class B> size_t operator()(const pair<A, B>& p) const {
        return (*this)((*this)(p.first) * 31 + (*this)(p.second));
    }
};

template <class K, class V> using umap = unordered_map<K, V, SafeHash>;
template <class K> using uset = unordered_set<K, SafeHash>;

// ---------- debug: dbg(a, v, mp) prints to stderr with -DLOCAL and compiles to nothing without it ----------
#ifdef LOCAL
template <class T> void show(const T& x);
template <class A, class B> void show(const pair<A, B>& p) {
    cerr << '(';
    show(p.first);
    cerr << ", ";
    show(p.second);
    cerr << ')';
}
template <class T> void show(const T& x) {
    if constexpr (requires { cerr << x; }) {
        cerr << x;
    } else {
        cerr << '{';
        bool first = true;
        for (const auto& e : x) {
            if (!first) cerr << ", ";
            show(e);
            first = false;
        }
        cerr << '}';
    }
}
template <class... Ts> void dbg_line(int line, const char* names, const Ts&... xs) {
    cerr << "[line " << line << "] " << names << " = ";
    ((show(xs), cerr << "  "), ...);
    cerr << endl;
}
#define dbg(...) dbg_line(__LINE__, #__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif
// -----------------------------------------------

// ===== Fenwick tree: point add, range sum. 0-indexed, half-open [l, r) =====
struct Fenwick {
    vll t;
    Fenwick(int n) : t(n + 1) {}
    void add(int i, ll v) { for (i++; i < (int)t.size(); i += i & -i) t[i] += v; }
    ll sum(int r) { ll s = 0; for (; r > 0; r -= r & -r) s += t[r]; return s; }  // [0, r)
    ll sum(int l, int r) { return sum(r) - sum(l); }
};

// ===== Ordered set (GCC only): a set that also answers rank and k-th =====
// s.order_of_key(x) = how many elements are < x;  *s.find_by_order(k) = k-th smallest, 0-indexed
// For duplicates, store pair<value, index>.
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
template <class T>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;

void solve() {

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // cout << fixed << setprecision(10);  // for floating-point answers

    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
