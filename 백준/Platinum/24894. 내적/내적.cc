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

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#frac
template <signed_integral T = i128>
class _frac{
    T p, q;
    template <bool Add, class F>
    _frac& calc(const _frac& a, const F& f){
        T r = a.p, s = a.q; f(r, s);
        if constexpr(Add){
            T g = gcd(q, s);
            T num = p * (s / g) + r * (q / g);
            T h = gcd(num, g);
            q = (q / g) * (s / h);
            p = num / h;
        }
        else{
            T g = gcd(p, s);
            T h = gcd(r, q);
            p = (p / g) * (r / h);
            q = (q / h) * (s / g);
            if(q < 0){ p = -p; q = -q; }
        }
        return *this;
    }
public:
    template <integral A = T, integral B = T>
    _frac(A p = 0, B q = 1){ set(p, q); }

    template <integral A, integral B>
    void set(A a, B b){
        T p = a, q = b;
        assert(q);
        if(q < 0){ p = -p; q = -q; }
        if(!p){ this->p = 0; this->q = 1; return; }
        T g = gcd(p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
    explicit operator ld() const{ return to_ld(); }
    _frac abs() const{ return p < 0 ? -*this : *this; }
    int sign() const{ return (p > 0) - (p < 0); }
    bool is_integer() const{ return q == 1; }
    T trunc() const{ return p / q; }
    T round() const{
        T r = p % q;
        if(r < 0) r = -r;
        return trunc() + (r >= q - r ? sign() : 0);
    }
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

    _frac& operator+=(const _frac& a){ return calc<true>(a, [](T&, T&){}); }
    _frac& operator-=(const _frac& a){ return calc<true>(a, [](T& p, T&){ p = -p; }); }
    _frac& operator*=(const _frac& a){ return calc<false>(a, [](T&, T&){}); }
    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        return calc<false>(a, [](T& p, T& q){ swap(p, q); });
    }

    friend bool operator==(const _frac& a, const _frac& b) = default;
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

template <class T>
using _frac_t = decltype([]{
    if constexpr(signed_integral<T>) return _frac<T>();
    else return T();
}());

// https://github.com/kss418/template/blob/master/docs/Others.md#convex-hull-trick
// https://github.com/kss418/template/blob/master/docs/Others.md#convex-hull-trick
class _cht{
public:
    struct line{
        ll a, b; line(){}
        line(ll a, ll b) : a(a), b(b){}
        line(pll p) : line(p.first, p.second){}

        template <class T>
        auto f(const T& x) const{
            auto y = eval(*this, x);
            if constexpr(integral<T>) return (ll)y;
            else if constexpr(floating_point<T>) return y;
            else return T(y, x.den());
        }
    };
private:
    bool is_min = 1; int idx = 0;
    vector<line> v;
    line id_line() const{ return is_min ? line(0, INF) : line(0, MINF); }
    bool chk(const line& a, const line& b, const line& c) const{
        i128 x1 = ((i128)a.b - b.b) * ((i128)c.a - b.a);
        i128 x2 = ((i128)b.b - c.b) * ((i128)b.a - a.a);
        return x1 >= x2;
    }

    template <class T>
    static auto eval(const line& l, const T& x){
        if constexpr(integral<T>) return (i128)l.a * (i128)x + l.b;
        else if constexpr(floating_point<T>) return (ld)l.a * (ld)x + l.b;
        else return (i128)l.a * x.num() + (i128)l.b * x.den();
    }

    template <class T>
    bool better(const line& a, const line& b, const T& x) const{
        auto y1 = eval(a, x), y2 = eval(b, x);
        return is_min ? y1 <= y2 : y1 >= y2;
    }

    bool better_same(const line& a, const line& b) const{
        return is_min ? a.b <= b.b : a.b >= b.b;
    }
public:
    _cht(bool is_min = 1){ clear(is_min); }
    void clear(bool is_min = 1){ this->is_min = is_min; v.clear(); idx = 0; }

    // 기울기 a: 최소 모드에서는 비증가, 최대 모드에서는 비감소 순서
    void add(line cur){ // O(1) amortized
        if(!v.empty() && v.back().a == cur.a){
            if(!better_same(cur, v.back())) return;
            v.pop_back();
        }
        while(v.size() >= 2 && chk(v[v.size() - 2], v.back(), cur)) v.pop_back();
        v.push_back(cur);
        if(idx >= (int)v.size()) idx = (int)v.size() - 1;
    }

    // x는 비감소 순서
    template <class T>
    line query_monotone(const T& x){ // O(1) amortized
        if(v.empty()) return id_line();
        while(idx + 1 < (int)v.size() && better(v[idx + 1], v[idx], x)) idx++;
        return v[idx];
    }

    template <class T>
    line query(const T& x) const{ // O(log n)
        if(v.empty()) return id_line();
        int lo = 0, hi = (int)v.size() - 1;
        while(lo < hi){
            int mid = midpoint(lo, hi);
            if(better(v[mid + 1], v[mid], x)) lo = mid + 1;
            else hi = mid;
        }
        return v[lo];
    }

    template <class T>
    auto value(const T& x) const{ return query(x).f(x); } // O(log n)

    template <class T>
    auto value_monotone(const T& x){ return query_monotone(x).f(x); } // O(1) amortized
}; _cht cht(0);

vector <pll> arr;
void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++){
        ll x, y; cin >> x >> y;
        arr.push_back({x, y});
    }
    sort(all(arr));
    
    ll result = 0; cht.add(arr[0]);
    for(int i = 1;i < n;i++){
        auto& [x, y] = arr[i];
        _frac <> q = cht.value(_frac<>(x, y));
        result = max<ll>(result, (q * y).num());
        cht.add({x, y});
    }

    cout << result;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
