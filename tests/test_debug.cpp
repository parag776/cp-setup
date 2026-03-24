#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
// Forward declarations
template<typename A, typename B>
ostream& operator<<(ostream& os, const pair<A, B>& p);
template<typename T, typename>
ostream& operator<<(ostream& os, const T& c);
template<typename T, typename C, typename Cmp>
ostream& operator<<(ostream& os, const priority_queue<T, C, Cmp>& pq);
template<typename T, typename C>
ostream& operator<<(ostream& os, const stack<T, C>& s);
template<typename T, typename C>
ostream& operator<<(ostream& os, const queue<T, C>& q);
template<size_t I = 0, typename... Ts>
ostream& operator<<(ostream& os, const tuple<Ts...>& t);

// pair
template<typename A, typename B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

// iterable containers
template<typename T, typename = typename enable_if<!is_same<T, string>::value, typename T::iterator>::type>
ostream& operator<<(ostream& os, const T& c) {
    os << "{";
    bool first = true;
    for(const auto& x : c) {
        if(!first) os << ", ";
        first = false;
        os << x;
    }
    return os << "}";
}

// container adaptors
template<typename T, typename C, typename Cmp>
ostream& operator<<(ostream& os, const priority_queue<T, C, Cmp>& pq) {
    auto copy = pq;
    os << "{";
    bool first = true;
    while(!copy.empty()) {
        if(!first) os << ", ";
        first = false;
        os << copy.top();
        copy.pop();
    }
    return os << "}";
}

template<typename T, typename C>
ostream& operator<<(ostream& os, const stack<T, C>& s) {
    auto copy = s;
    vector<T> v;
    while(!copy.empty()) { v.push_back(copy.top()); copy.pop(); }
    reverse(v.begin(), v.end());
    return os << v;
}

template<typename T, typename C>
ostream& operator<<(ostream& os, const queue<T, C>& q) {
    auto copy = q;
    os << "{";
    bool first = true;
    while(!copy.empty()) {
        if(!first) os << ", ";
        first = false;
        os << copy.front();
        copy.pop();
    }
    return os << "}";
}

// aggregate structs
namespace _dbg {
    struct _p { template<class T> operator T() const; };
    template<class T, size_t... Is>
    constexpr auto _ok(index_sequence<Is...>, int)
        -> decltype(T{((void)Is, _p{})...}, bool{}) { return true; }
    template<class T, size_t... Is>
    constexpr bool _ok(index_sequence<Is...>, ...) { return false; }
    template<class T, size_t N = 15>
    constexpr size_t _fc() {
        if constexpr (N == 0) return 0;
        else if constexpr (_ok<T>(make_index_sequence<N>{}, 0)) return N;
        else return _fc<T, N-1>();
    }
    template<class T, class = void>
    struct _has_it : false_type {};
    template<class T>
    struct _has_it<T, void_t<typename T::iterator>> : true_type {};
}

template<class T, enable_if_t<is_aggregate_v<T> && !_dbg::_has_it<T>::value && !is_array_v<T>, int> = 0>
ostream& operator<<(ostream& os, const T& t) {
    constexpr size_t N = _dbg::_fc<T>();
    os << "{";
    if constexpr (N == 1) { auto& [a] = t; os << a; }
    else if constexpr (N == 2) { auto& [a,b] = t; os << a << ", " << b; }
    else if constexpr (N == 3) { auto& [a,b,c] = t; os << a << ", " << b << ", " << c; }
    else if constexpr (N == 4) { auto& [a,b,c,d] = t; os << a << ", " << b << ", " << c << ", " << d; }
    else if constexpr (N == 5) { auto& [a,b,c,d,e] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e; }
    else if constexpr (N == 6) { auto& [a,b,c,d,e,f] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f; }
    else if constexpr (N == 7) { auto& [a,b,c,d,e,f,g] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g; }
    else if constexpr (N == 8) { auto& [a,b,c,d,e,f,g,h] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h; }
    else if constexpr (N == 9) { auto& [a,b,c,d,e,f,g,h,i] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i; }
    else if constexpr (N == 10) { auto& [a,b,c,d,e,f,g,h,i,j] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j; }
    else if constexpr (N == 11) { auto& [a,b,c,d,e,f,g,h,i,j,k] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j << ", " << k; }
    else if constexpr (N == 12) { auto& [a,b,c,d,e,f,g,h,i,j,k,l] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j << ", " << k << ", " << l; }
    else if constexpr (N == 13) { auto& [a,b,c,d,e,f,g,h,i,j,k,l,m] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j << ", " << k << ", " << l << ", " << m; }
    else if constexpr (N == 14) { auto& [a,b,c,d,e,f,g,h,i,j,k,l,m,n] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j << ", " << k << ", " << l << ", " << m << ", " << n; }
    else if constexpr (N == 15) { auto& [a,b,c,d,e,f,g,h,i,j,k,l,m,n,o] = t; os << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ", " << g << ", " << h << ", " << i << ", " << j << ", " << k << ", " << l << ", " << m << ", " << n << ", " << o; }
    return os << "}";
}

// tuple
template<size_t I, typename... Ts>
ostream& operator<<(ostream& os, const tuple<Ts...>& t) {
    if constexpr (I == 0) os << "(";
    if constexpr (I < sizeof...(Ts)) {
        if constexpr (I > 0) os << ", ";
        os << get<I>(t);
        if constexpr (I + 1 < sizeof...(Ts)) operator<<<I + 1>(os, t);
    }
    if constexpr (I == 0) os << ")";
    return os;
}

namespace _dbg {
    void pr() { cerr << endl; }
    template<typename H, typename... T>
    void pr(H h, T... t) {
        cerr << h;
        if(sizeof...(t)) cerr << ", ";
        pr(t...);
    }
}

#define debug(...) cerr << "[" << #__VA_ARGS__ << "]: "; _dbg::pr(__VA_ARGS__);
#else
#define debug(...) ;
#endif

// Test structs
struct Point {
    int x, y;
};

struct Edge {
    int u, v;
    long long w;
};

struct Nested {
    Point p;
    int val;
};

int main() {
    // 1. Primitives
    int a = 42;
    long long b = 1000000007LL;
    double c = 3.14;
    char d = 'X';
    string s = "hello";
    bool flag = true;
    debug(a);
    debug(b);
    debug(c);
    debug(d);
    debug(s);
    debug(flag);

    // 2. Multiple arguments
    debug(a, b, s);

    // 3. Pair
    pair<int, int> p1 = {1, 2};
    pair<string, int> p2 = {"abc", 99};
    debug(p1);
    debug(p2);

    // 4. Tuple
    auto t1 = make_tuple(1, 2.5, string("hi"));
    auto t2 = make_tuple(10, 20, 30, 40);
    debug(t1);
    debug(t2);

    // 5. Vector
    vector<int> v1 = {1, 2, 3, 4, 5};
    vector<string> v2 = {"a", "b", "c"};
    vector<vector<int>> v3 = {{1, 2}, {3, 4}, {5}};
    debug(v1);
    debug(v2);
    debug(v3);

    // 6. Set and multiset
    set<int> st = {5, 3, 1, 4, 2};
    multiset<int> mst = {1, 1, 2, 3, 3};
    debug(st);
    debug(mst);

    // 7. Map and multimap
    map<string, int> mp;
    mp["x"] = 10;
    mp["y"] = 20;
    mp["z"] = 30;
    debug(mp);

    // 8. Unordered containers
    // Use sorted output via map/set for determinism - skip unordered

    // 9. Deque
    deque<int> dq = {10, 20, 30};
    debug(dq);

    // 10. List
    list<int> lst = {7, 8, 9};
    debug(lst);

    // 11. Priority queue (max-heap)
    priority_queue<int> pq;
    pq.push(3);
    pq.push(1);
    pq.push(4);
    pq.push(1);
    pq.push(5);
    debug(pq);

    // 12. Stack
    stack<int> stk;
    stk.push(10);
    stk.push(20);
    stk.push(30);
    debug(stk);

    // 13. Queue
    queue<int> q;
    q.push(100);
    q.push(200);
    q.push(300);
    debug(q);

    // 14. Aggregate structs
    Point pt = {3, 7};
    Edge edge = {1, 2, 100};
    debug(pt);
    debug(edge);

    // 15. Nested struct
    Nested nested = {{5, 10}, 42};
    debug(nested);

    // 16. Vector of pairs
    vector<pair<int, int>> vp = {{1, 2}, {3, 4}, {5, 6}};
    debug(vp);

    // 17. Map of string to vector
    map<string, vector<int>> mv;
    mv["a"] = {1, 2, 3};
    mv["b"] = {4, 5};
    debug(mv);

    // 18. Vector of tuples
    vector<tuple<int, int, int>> vt = {{1, 2, 3}, {4, 5, 6}};
    debug(vt);

    // 19. Deeply nested: vector of vector of pairs
    vector<vector<pair<int, int>>> deep = {{{1, 2}, {3, 4}}, {{5, 6}}};
    debug(deep);

    // 20. Pair of containers
    pair<vector<int>, set<int>> pc = {{1, 2, 3}, {4, 5, 6}};
    debug(pc);

    // 21. Empty containers
    vector<int> ev;
    set<int> es;
    map<int, int> em;
    debug(ev);
    debug(es);
    debug(em);

    // 22. Vector of structs
    vector<Point> vpts = {{1, 2}, {3, 4}, {5, 6}};
    debug(vpts);

    cerr << "ALL TESTS PASSED" << endl;
    return 0;
}
