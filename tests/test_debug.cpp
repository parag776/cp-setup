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

// ============================================================
// STRUCT DEFINITIONS — all field counts 1 through 15
// ============================================================
struct S1 { int a; };
struct S2 { int a; string b; };
struct S3 { int a; double b; char c; };
struct S4 { int a; int b; int c; int d; };
struct S5 { int a; int b; int c; int d; int e; };
struct S6 { int a; int b; int c; int d; int e; int f; };
struct S7 { int a; int b; int c; int d; int e; int f; int g; };
struct S8 { int a; int b; int c; int d; int e; int f; int g; int h; };
struct S9 { int a; int b; int c; int d; int e; int f; int g; int h; int i; };
struct S10 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; };
struct S11 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; int k; };
struct S12 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; int k; int l; };
struct S13 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; int k; int l; int m; };
struct S14 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; int k; int l; int m; int n; };
struct S15 { int a; int b; int c; int d; int e; int f; int g; int h; int i; int j; int k; int l; int m; int n; int o; };

// Struct with mixed field types
struct Mixed { string name; int age; double score; vector<int> data; pair<int,int> pos; };

// Nested structs (4 levels)
struct L4 { int x; string y; };
struct L3 { L4 inner; int z; };
struct L2 { L3 inner; string tag; };
struct L1 { L2 inner; int id; };

// Struct with container fields
struct Graph { int n; vector<vector<pair<int,int>>> adj; };
struct Player { string name; int score; vector<int> history; };
struct Config { string name; int version; tuple<int,int,int> rgb; };

int main() {
    // ========================================
    // SECTION 1: PRIMITIVES
    // ========================================
    int i1 = 0;
    int i2 = -1;
    int i3 = 2147483647; // INT_MAX
    long long ll1 = 0LL;
    long long ll2 = -1LL;
    long long ll3 = 1000000000000000000LL;
    double d1 = 0.0;
    double d2 = -1.5;
    double d3 = 3.14;
    char c1 = 'A';
    char c2 = 'z';
    char c3 = '0';
    string s1 = "";
    string s2 = "hello";
    string s3 = "a b c";
    bool b1 = true;
    bool b2 = false;

    debug(i1) debug(i2) debug(i3)
    debug(ll1) debug(ll2) debug(ll3)
    debug(d1) debug(d2) debug(d3)
    debug(c1) debug(c2) debug(c3)
    debug(s1) debug(s2) debug(s3)
    debug(b1) debug(b2)

    // ========================================
    // SECTION 2: PAIRS
    // ========================================
    pair<int,int> p1 = {0,0};
    pair<int,int> p2 = {-1, 1};
    pair<string,int> p3 = {"abc", 42};
    pair<int,string> p4 = {99, "xyz"};
    pair<double,char> p5 = {3.14, 'X'};
    pair<pair<int,int>,pair<int,int>> p6 = {{1,2},{3,4}};
    pair<pair<pair<int,int>,int>,int> p7 = {{{1,2},3},4};
    pair<vector<int>,set<int>> p8 = {{1,2,3},{4,5,6}};

    debug(p1) debug(p2) debug(p3) debug(p4)
    debug(p5) debug(p6) debug(p7) debug(p8)

    // ========================================
    // SECTION 3: TUPLES
    // ========================================
    auto t1 = make_tuple(1);
    auto t2 = make_tuple(1, 2);
    auto t3 = make_tuple(1, 2, 3);
    auto t4 = make_tuple(1, 2, 3, 4);
    auto t5 = make_tuple(1, 2, 3, 4, 5);
    auto t_mixed = make_tuple(42, "hello", 3.14, 'X');
    auto t_nested = make_tuple(make_tuple(1,2), make_tuple(3,4));
    auto t_with_vec = make_tuple(vector<int>{1,2,3}, pair<int,int>{4,5}, "end");

    debug(t1) debug(t2) debug(t3) debug(t4) debug(t5)
    debug(t_mixed) debug(t_nested) debug(t_with_vec)

    // ========================================
    // SECTION 4: VECTORS
    // ========================================
    vector<int> v_empty;
    vector<int> v_single = {42};
    vector<int> v_many = {1,2,3,4,5,6,7,8,9,10};
    vector<string> v_str = {"a", "bb", "ccc"};
    vector<vector<int>> v_2d = {{1,2},{3,4},{5,6}};
    vector<vector<vector<int>>> v_3d = {{{1,2},{3}},{{4,5,6}}};
    vector<vector<vector<vector<int>>>> v_4d = {{{{1,2},{3}},{{4,5}}},{{{6},{7,8,9}}}};
    vector<pair<int,int>> v_pair = {{1,2},{3,4},{5,6}};
    vector<tuple<int,string,double>> v_tuple = {{1,"a",1.1},{2,"b",2.2}};

    debug(v_empty) debug(v_single) debug(v_many)
    debug(v_str) debug(v_2d) debug(v_3d) debug(v_4d)
    debug(v_pair) debug(v_tuple)

    // ========================================
    // SECTION 5: SETS
    // ========================================
    set<int> s_empty;
    set<int> s_single = {42};
    set<int> s_many = {5,3,1,4,2};
    set<string> s_str = {"z","a","m"};
    set<pair<int,int>> s_pair = {{1,2},{3,4},{1,3}};
    set<vector<int>> s_vec = {{1,2,3},{1,2},{1}};
    multiset<int> ms = {1,1,2,2,3,3,3};

    debug(s_empty) debug(s_single) debug(s_many)
    debug(s_str) debug(s_pair) debug(s_vec) debug(ms)

    // ========================================
    // SECTION 6: MAPS
    // ========================================
    map<int,int> m_empty;
    map<int,int> m_single = {{1,10}};
    map<int,int> m_many = {{1,10},{2,20},{3,30}};
    map<string,int> m_str = {{"a",1},{"b",2},{"c",3}};
    map<string,vector<int>> m_vec = {{"x",{1,2}},{"y",{3,4,5}}};
    map<pair<int,int>,string> m_pair = {{{1,2},"ab"},{{3,4},"cd"}};
    map<int,map<int,int>> m_nested = {{1,{{10,100},{20,200}}},{2,{{30,300}}}};

    debug(m_empty) debug(m_single) debug(m_many)
    debug(m_str) debug(m_vec) debug(m_pair) debug(m_nested)

    // ========================================
    // SECTION 7: DEQUE + LIST + ARRAY
    // ========================================
    deque<int> dq_empty;
    deque<int> dq = {1,2,3,4};
    deque<pair<int,int>> dq_pair = {{1,2},{3,4}};
    list<int> lst_empty;
    list<int> lst = {10,20,30};
    list<string> lst_str = {"a","b","c"};
    array<int,5> arr = {1,2,3,4,5};
    array<int,0> arr_empty = {};

    debug(dq_empty) debug(dq) debug(dq_pair)
    debug(lst_empty) debug(lst) debug(lst_str)
    debug(arr) debug(arr_empty)

    // ========================================
    // SECTION 8: PRIORITY QUEUE
    // ========================================
    priority_queue<int> pq_empty;
    debug(pq_empty)

    priority_queue<int> pq_single;
    pq_single.push(42);
    debug(pq_single)

    priority_queue<int> pq_max;
    for(int x : {3,1,4,1,5,9,2,6}) pq_max.push(x);
    debug(pq_max)

    priority_queue<int, vector<int>, greater<int>> pq_min;
    for(int x : {3,1,4,1,5}) pq_min.push(x);
    debug(pq_min)

    priority_queue<pair<int,int>> pq_pair;
    pq_pair.push({1,2}); pq_pair.push({3,4}); pq_pair.push({2,5});
    debug(pq_pair)

    // ========================================
    // SECTION 9: STACK
    // ========================================
    stack<int> stk_empty;
    debug(stk_empty)

    stack<int> stk;
    stk.push(1); stk.push(2); stk.push(3);
    debug(stk)

    stack<pair<int,int>> stk_pair;
    stk_pair.push({1,2}); stk_pair.push({3,4});
    debug(stk_pair)

    stack<vector<pair<int,int>>> stk_deep;
    stk_deep.push({{1,2},{3,4}});
    stk_deep.push({{5,6}});
    debug(stk_deep)

    // ========================================
    // SECTION 10: QUEUE
    // ========================================
    queue<int> q_empty;
    debug(q_empty)

    queue<int> q;
    q.push(100); q.push(200); q.push(300);
    debug(q)

    queue<vector<int>> q_vec;
    q_vec.push({1,2}); q_vec.push({3,4,5});
    debug(q_vec)

    queue<map<int,int>> q_map;
    q_map.push({{1,10},{2,20}});
    q_map.push({{3,30}});
    debug(q_map)

    // ========================================
    // SECTION 11: STRUCTS 1-15 FIELDS
    // ========================================
    S1 s_1 = {1};
    S2 s_2 = {1, "two"};
    S3 s_3 = {1, 2.5, 'c'};
    S4 s_4 = {1,2,3,4};
    S5 s_5 = {1,2,3,4,5};
    S6 s_6 = {1,2,3,4,5,6};
    S7 s_7 = {1,2,3,4,5,6,7};
    S8 s_8 = {1,2,3,4,5,6,7,8};
    S9 s_9 = {1,2,3,4,5,6,7,8,9};
    S10 s_10 = {1,2,3,4,5,6,7,8,9,10};
    S11 s_11 = {1,2,3,4,5,6,7,8,9,10,11};
    S12 s_12 = {1,2,3,4,5,6,7,8,9,10,11,12};
    S13 s_13 = {1,2,3,4,5,6,7,8,9,10,11,12,13};
    S14 s_14 = {1,2,3,4,5,6,7,8,9,10,11,12,13,14};
    S15 s_15 = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};

    debug(s_1) debug(s_2) debug(s_3) debug(s_4) debug(s_5)
    debug(s_6) debug(s_7) debug(s_8) debug(s_9) debug(s_10)
    debug(s_11) debug(s_12) debug(s_13) debug(s_14) debug(s_15)

    // ========================================
    // SECTION 12: STRUCT WITH MIXED FIELDS
    // ========================================
    Mixed mx = {"alice", 25, 3.9, {90,85,92}, {3,4}};
    debug(mx)

    // ========================================
    // SECTION 13: NESTED STRUCTS (4 LEVELS)
    // ========================================
    L4 l4 = {42, "deep"};
    L3 l3 = {l4, 99};
    L2 l2 = {l3, "mid"};
    L1 l1 = {l2, 1};
    debug(l4) debug(l3) debug(l2) debug(l1)

    // ========================================
    // SECTION 14: STRUCTS IN CONTAINERS
    // ========================================
    vector<S2> v_s2 = {{1,"a"},{2,"b"},{3,"c"}};
    debug(v_s2)

    map<int, S3> m_s3 = {{1,{10,1.1,'x'}},{2,{20,2.2,'y'}}};
    debug(m_s3)

    L4 l4a2 = {42,"d"};
    L3 l3a2 = {l4a2, 99};
    L2 l2a2 = {l3a2, "m"};
    L1 l1a = {l2a2, 1};
    L4 l4b2 = {7,"e"};
    L3 l3b2 = {l4b2, 88};
    L2 l2b2 = {l3b2, "n"};
    L1 l1b = {l2b2, 2};
    vector<L1> v_l1 = {l1a, l1b};
    debug(v_l1)

    // ========================================
    // SECTION 15: STRUCT WITH CONTAINERS
    // ========================================
    Player pl = {"bob", 100, {10,20,30,40}};
    debug(pl)

    Graph g;
    g.n = 3;
    g.adj = {{{1,5},{2,3}},{{0,5},{2,1}},{{0,3},{1,1}}};
    debug(g)

    // ========================================
    // SECTION 16: ADAPTORS IN TUPLES
    // ========================================
    priority_queue<int> pq_t;
    pq_t.push(50); pq_t.push(10); pq_t.push(30);
    stack<int> stk_t;
    stk_t.push(1); stk_t.push(2);
    queue<int> q_t;
    q_t.push(100); q_t.push(200);
    auto adaptor_tuple = make_tuple(pq_t, stk_t, q_t);
    debug(adaptor_tuple)

    // ========================================
    // SECTION 17: DEEPLY NESTED (5-6 LEVELS)
    // ========================================
    vector<map<int, vector<set<pair<int,int>>>>> depth5 = {
        {{1, {{{1,2},{3,4}}, {{5,6},{7,8}}}},
         {2, {{{9,10}}}}}
    };
    debug(depth5)

    map<string, vector<vector<map<int, pair<int,int>>>>> depth6 = {
        {"x", {{{{1,{10,20}},{2,{30,40}}}, {{3,{50,60}}}}}},
        {"y", {{{{4,{70,80}}}}}}
    };
    debug(depth6)

    // ========================================
    // SECTION 18: CROSS-TYPE NESTING
    // ========================================
    vector<map<string, vector<tuple<pair<int,int>, string>>>> monster = {
        {{"a", {{{1,2},"one"}, {{3,4},"two"}}},
         {"b", {{{5,6},"three"}}}},
        {{"c", {{{7,8},"four"}, {{9,10},"five"}}}}
    };
    debug(monster)

    map<string, vector<tuple<S2, string, int>>> inception = {
        {"L1", {{{1,"x"}, "p1", 100}, {{2,"y"}, "p2", 200}}},
        {"L2", {{{3,"z"}, "p3", 300}}}
    };
    debug(inception)

    // ========================================
    // SECTION 19: MULTI-ARG DEBUG
    // ========================================
    debug(i1, s2, v_single, p1)
    debug(s_1, s_5, s_10, s_15)
    debug(pq_max, stk, q)

    // ========================================
    // SECTION 20: NO-SEMICOLON SYNTAX
    // ========================================
    int nosemi = 777;
    debug(nosemi)
    debug(nosemi)
    vector<int> nosemi_v = {1,2,3};
    debug(nosemi_v)

    // ========================================
    // SECTION 21: BITSET
    // ========================================
    bitset<8> bs1(0);
    bitset<8> bs2(255);
    bitset<8> bs3(42);
    bitset<16> bs4(12345);
    debug(bs1) debug(bs2) debug(bs3) debug(bs4)

    // ========================================
    // SECTION 22: ARRAY
    // ========================================
    array<int,3> a3 = {10,20,30};
    array<pair<int,int>,2> a_pair = {{{1,2},{3,4}}};
    debug(a3) debug(a_pair)

    // ========================================
    // SECTION 23: EDGE CASES
    // ========================================
    // Single char string
    string s_char = "x";
    debug(s_char)
    // String with spaces
    string s_space = "hello world";
    debug(s_space)
    // Negative numbers in containers
    vector<int> v_neg = {-3,-2,-1,0,1,2,3};
    debug(v_neg)
    // Large numbers
    vector<long long> v_ll = {1000000000000000000LL, -1000000000000000000LL};
    debug(v_ll)
    // Nested empty
    vector<vector<int>> v_nested_empty = {{},{},{}};
    debug(v_nested_empty)
    // Map with empty vector values
    map<int,vector<int>> m_ev = {{1,{}},{2,{}}};
    debug(m_ev)
    // Pair of empty containers
    pair<vector<int>,vector<int>> p_empty = {{},{}};
    debug(p_empty)
    // Tuple with empty
    auto t_empty = make_tuple(vector<int>{}, string(""), 0);
    debug(t_empty)
    // Struct with empty fields
    Mixed mx_empty = {"", 0, 0.0, {}, {0,0}};
    debug(mx_empty)

    cerr << "ALL TESTS PASSED" << endl;
    return 0;
}
