#include <bits/stdc++.h>
#define fastio cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
#define all(x) (x).begin(), (x).end()
#define x first 
#define y second
using namespace std; using ll = long long; using u64 = uint64_t;
using ld = long double; using pld = pair<ld, ld>;
using i128 = __int128_t; using f128 = __float128; 
using pll = pair<ll, ll>; using tll = tuple<ll, ll, ll>;
ll n, m, k, t = 1; string s;

constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr ll MINF = 0xc0c0c0c0c0c0c0c0;
constexpr ll MAX = 201010; // SET MAX SIZE
constexpr ll MOD = 998244353;

// https://github.com/kss418/template/blob/master/docs/Geometry.md#frac
template <signed_integral T = i128>
class _frac{
private:
    T p, q;
public:
    _frac(T p = 0, T q = 1){ set(p, q); }
    void set(T p, T q){
        assert(q);
        if(q < 0){ p = -p; q = -q; }
        if(!p){ this->p = 0; this->q = 1; return; }
        T g = gcd(p < 0 ? -p : p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
    T floor() const{ return p / q - (p % q < 0); }
    T ceil() const{ return p / q + (p % q > 0); }

    _frac operator-() const{ return _frac(-p, q); }
    _frac inv() const{ assert(p != 0); return _frac(q, p); }

    _frac pow(u64 k) const{ // O(log k)
        _frac ret(1), a = *this;
        while(k){
            if(k & 1) ret *= a;
            k >>= 1;
            if(k) a *= a;
        }
        return ret;
    }

    _frac& operator+=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) + a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator-=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) - a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator*=(const _frac& a){
        T g = gcd(p < 0 ? -p : p, a.q), h = gcd(a.p < 0 ? -a.p : a.p, q);
        T num = (p / g) * (a.p / h), den = (q / h) * (a.q / g);
        p = num; q = den;
        return *this;
    }

    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        T g = gcd(p < 0 ? -p : p, a.p < 0 ? -a.p : a.p), h = gcd(q, a.q);
        T num = (p / g) * (a.q / h), den = (q / h) * (a.p / g);
        if(den < 0){ num = -num; den = -den; }
        p = num; q = den;
        return *this;
    }

    friend bool operator==(const _frac& a, const _frac& b) = default;
    friend bool operator==(const _frac& a, T b){ return a.q == 1 && a.p == b; }
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

class mt_policy{
public:
    class node{
    public:
        _frac <> v;
        node(_frac <> v) : v(v){}
        bool operator < (const node& ot) const{ return v < ot.v; }
    };
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#merge-sort-tree
template <class policy = mt_policy>
class _mt{
    bool base;
public:
    using node = typename policy::node;
private:
    vector <vector <node>> seg;
    int n, sz = 1;
    static int count_node(const vector<node>& cur, const node& v, bool is_greater, bool is_less, bool is_eq){
        int ret = 0;
        auto lb = lower_bound(all(cur), v);
        auto ub = upper_bound(all(cur), v);
        if(is_eq) ret += (int)(ub - lb);                  
        if(is_greater) ret += (int)(cur.end() - ub);
        if(is_less) ret += (int)(lb - cur.begin());
        return ret; 
    }

    int query(int st, int en, const node& v, bool is_greater, bool is_less, bool is_eq) const{
        st = max(st, (int)base); en = min(en, n);
        if(n < base || st > en) return 0;
        int l = sz + st, r = sz + en, ret = 0;
        while(l <= r){
            if(l & 1) ret += count_node(seg[l++], v, is_greater, is_less, is_eq);
            if(!(r & 1)) ret += count_node(seg[r--], v, is_greater, is_less, is_eq);
            l >>= 1; r >>= 1;
        }
        return ret;
    }
public:
    _mt(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _mt(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n log n)
    void clear(int n, bool base = 1){ // O(n)
        this->n = n; this->base = base; sz = 1; while(sz < n + 1) sz <<= 1;
        seg.assign(2 * sz, {});
    }

    void make(span<const node> arr){ // O(n log n)
        if(arr.empty()){ clear(base - 1, base); return; }
        clear((int)arr.size() - 1, base);
        for(int i = base; i <= n; i++) seg[sz + i].assign(1, arr[i]);
        for(int i = sz - 1; i >= 1; i--){
            auto &l = seg[i << 1], &r = seg[i << 1 | 1], &cur = seg[i];
            cur.clear(); cur.reserve(l.size() + r.size());
            merge(all(l), all(r), back_inserter(cur));
        }
    }

    void update(int idx, const node& v){ // O(n)
        if(idx < base || idx > n) return;
        int p = sz + idx; seg[p].assign(1, v); 
        for(int i = p >> 1;i >= 1;i >>= 1){
            auto &l = seg[i << 1], &r = seg[i << 1 | 1], &cur = seg[i];
            cur.clear(); cur.reserve(l.size() + r.size());
            merge(all(l), all(r), back_inserter(cur));
        }
    }

    int greater(int st, int en, const node& v) const{ return query(st, en, v, 1, 0, 0); } // O(log^2 n)
    int less(int st, int en, const node& v) const{ return query(st, en, v, 0, 1, 0); } // O(log^2 n)
    int geq(int st, int en, const node& v) const{ return query(st, en, v, 1, 0, 1); } // O(log^2 n)
    int leq(int st, int en, const node& v) const{ return query(st, en, v, 0, 1, 1); } // O(log^2 n)
    int eq(int st, int en, const node& v) const{ return query(st, en, v, 0, 0, 1); } // O(log^2 n)
};

vector <pll> arr;
map <ll, ll> mp;
vector <mt_policy::node> tmp;

void run(){
    cin >> n; _mt mt = {n - 1, 0};
    for(int i = 1;i <= n;i++){
        ll a, b; cin >> a >> b;
        arr.push_back({a, b});
    }

    sort(all(arr));
    for(int i = 0;i < n;i++){
        mp[arr[i].x] = i;
        _frac <> now = {arr[i].y, arr[i].x};
        tmp.emplace_back(now);
    }
    mt.make(tmp);

    cin >> m; mp[0] = -1;
    while(m--){
        ll a, b; cin >> a >> b;
        ll idx = (--mp.upper_bound(a))->y;
        cout << mt.leq(0, idx, _frac<>(b, a)) << "\n";
    }
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}