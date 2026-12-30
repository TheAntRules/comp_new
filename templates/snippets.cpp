// Paste a block into template.cpp only when a problem needs it.
// Every block assumes the template's includes and aliases (ll, vi, vll, MOD).

// ===== DSU: connected components, "merge these two groups" =====
struct DSU {
    vi p;  // p[root] = -size, p[other] = parent
    int comps;
    DSU(int n) : p(n, -1), comps(n) {}
    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    int size(int x) { return -p[find(x)]; }
    bool unite(int a, int b) {  // false if they were already together
        a = find(a), b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b], p[b] = a, comps--;
        return true;
    }
};

// ===== Fenwick tree: point add, range sum. 0-indexed, half-open [l, r) =====
struct Fenwick {
    vll t;
    Fenwick(int n) : t(n + 1) {}
    void add(int i, ll v) { for (i++; i < (int)t.size(); i += i & -i) t[i] += v; }
    ll sum(int r) { ll s = 0; for (; r > 0; r -= r & -r) s += t[r]; return s; }  // [0, r)
    ll sum(int l, int r) { return sum(r) - sum(l); }
};

// ===== Segment tree: point set, range query. 0-indexed, half-open [l, r) =====
// Change T, ID and op per problem. op must be associative; it need not be commutative.
struct SegTree {
    using T = ll;
    static constexpr T ID = LLONG_MAX;                        // op(x, ID) == x
    static T op(const T& a, const T& b) { return min(a, b); }
    int n;
    vector<T> t;
    SegTree(const vector<T>& a) : n(a.size()), t(2 * a.size(), ID) {
        copy(a.begin(), a.end(), t.begin() + n);
        for (int i = n - 1; i > 0; i--) t[i] = op(t[2 * i], t[2 * i + 1]);
    }
    void set(int i, T v) {
        for (t[i += n] = v; i > 1;) i /= 2, t[i] = op(t[2 * i], t[2 * i + 1]);
    }
    T query(int l, int r) {
        T a = ID, b = ID;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) a = op(a, t[l++]);
            if (r & 1) b = op(t[--r], b);
        }
        return op(a, b);
    }
};

// ===== Modular arithmetic: Python's pow(a, e, m), and nCr mod a prime =====
ll power(ll a, ll e, ll m = MOD) {
    ll r = 1 % m;
    for (a = (a % m + m) % m; e > 0; e /= 2, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}
struct Comb {
    vll f, g;
    ll m;
    Comb(int n, ll m = MOD) : f(n + 1, 1), g(n + 1, 1), m(m) {
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % m;
        g[n] = power(f[n], m - 2, m);
        for (int i = n; i > 0; i--) g[i - 1] = g[i] * i % m;
    }
    ll nCr(int n, int r) { return r < 0 || r > n ? 0 : f[n] * g[r] % m * g[n - r] % m; }
};

// ===== Randomized hash, so anti-hash tests miss it: unordered_map<ll, int, SafeHash> =====
struct SafeHash {
    size_t operator()(uint64_t x) const {
        static const uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
        x += seed + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
};

// ===== Ordered set (GCC only): a set that also answers rank and k-th =====
// s.order_of_key(x) = how many elements are < x;  *s.find_by_order(k) = k-th smallest, 0-indexed
// For duplicates, store pair<value, index>.
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
template <class T>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;
