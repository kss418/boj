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
ll tc = 1;

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#modint
template <u64 mod> requires (mod > 0)
class _mint{
private:
    using mint = _mint;
    using u128 = __uint128_t;
    u64 v;
public:
    constexpr _mint(i128 v = 0) : v(norm(v)){}
    static constexpr u64 get_mod(){ return mod; }
    constexpr u64 get_value() const{ return v; }
    static constexpr u64 norm(i128 x){ x %= mod; return (u64)(x < 0 ? x + mod : x); }
    static constexpr tuple <u64, i128, i128> gcd(u64 a, u64 b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    constexpr mint inv() const{
        assert(v);
        auto [g, x, y] = gcd(v, mod);
        assert(g == 1);
        return mint(x);
    }

    constexpr mint pow(u64 e) const{
        mint a = *this, ret(1);
        while(e){
            if(e & 1) ret *= a;
            a *= a; e >>= 1;
        }
        return ret;
    }

    constexpr mint& operator+=(const mint& a){
        u64 b = a.v;
        if(v >= mod - b) v -= mod - b;
        else v += b;
        return *this;
    }

    constexpr mint& operator-=(const mint& a){
        u64 b = a.v;
        if(v < b) v += mod - b;
        else v -= b;
        return *this;
    }

    constexpr mint& operator*=(const mint& a){ v = (u64)((u128)v * a.v % mod); return *this; }
    constexpr mint& operator/=(const mint& a){ return *this *= a.inv(); }
    friend constexpr mint operator+(mint a, const mint& b){ return a += b; }
    friend constexpr mint operator-(mint a, const mint& b){ return a -= b; }
    friend constexpr mint operator*(mint a, const mint& b){ return a *= b; }
    friend constexpr mint operator/(mint a, const mint& b){ return a /= b; }
    friend constexpr bool operator==(const mint& a, const mint& b){ return a.v == b.v; }
    constexpr mint operator+() const{ return *this; }
    constexpr mint operator-() const{ auto ret = *this; ret.v = v ? mod - v : 0; return ret; }
    friend ostream& operator<<(ostream& out, const mint& a){ return out << a.v; }
    friend istream& operator>>(istream& in, mint& a){ ll v; if(in >> v) a = v; return in; }
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#mod_matrix
template <u64 mod = 998244353>
class _mod_matrix{ // 0-based index, Require _mint
public:
    using mint = _mint<mod>;
private:
    int n, m; vector <mint> arr;
public:
    _mod_matrix() : n(0), m(0){}
    _mod_matrix(int n, int m) : n(n), m(m), arr(1LL * n * m){}

    void clear(int n, int m){ // O(nm)
        arr.assign(1LL * n * m, 0);
        this->n = n; this->m = m;
    }

    int rows() const{ return n; } // O(1)
    int cols() const{ return m; } // O(1)

    mint& at(int i, int j){ return arr[1LL * i * m + j]; }
    const mint& at(int i, int j) const{ return arr[1LL * i * m + j]; }
    void add(int i, int j, i128 v){ at(i, j) += v; }
    void set(int i, int j, i128 v){ at(i, j) = v; }

    static _mod_matrix id(int n){
        _mod_matrix ret(n, n);
        for(int i = 0; i < n; i++) ret.at(i, i) = 1;
        return ret;
    }

    _mod_matrix& operator+=(const _mod_matrix& ot){
        assert(n == ot.n && m == ot.m);
        for(ll i = 0;i < arr.size();i++) arr[i] += ot.arr[i];
        return *this;
    }

    _mod_matrix& operator-=(const _mod_matrix& ot){
        assert(n == ot.n && m == ot.m);
        for(ll i = 0;i < arr.size();i++) arr[i] -= ot.arr[i];
        return *this;
    }

    _mod_matrix& operator*=(const _mod_matrix& ot){
        assert(m == ot.n);
        _mod_matrix ret(n, ot.m);
        for(int i = 0; i < n; i++){
            for(int k = 0; k < m; k++){
                const mint v = at(i, k);
                if(!v.get_value()) continue;
                for(int j = 0; j < ot.m; j++) ret.at(i, j) += v * ot.at(k, j);
            }
        }
        m = ret.m; arr.swap(ret.arr);
        return *this;
    }

    friend _mod_matrix operator+(_mod_matrix a, const _mod_matrix& b){ a += b; return a; }
    friend _mod_matrix operator-(_mod_matrix a, const _mod_matrix& b){ a -= b; return a; }
    friend _mod_matrix operator*(_mod_matrix a, const _mod_matrix& b){ a *= b; return a; }
    friend bool operator==(const _mod_matrix& a, const _mod_matrix& b) = default;

    _mod_matrix pow(u64 k) const{ // n*n matrix
        assert(n == m);
        _mod_matrix base = *this, ret = id(n);
        while(k > 0){
            if(k & 1) ret *= base;
            k >>= 1;
            if(k) base *= base;
        }
        return ret;
    }

    _mod_matrix pow_sum(u64 k) const{ // O(n^3 log k)
        assert(n == m);
        if(!k) return _mod_matrix(n, n);
        if(k == 1) return id(n);
        _mod_matrix base = *this, sum = id(n), ret(n, n);
        while(k){
            if(k & 1) ret = sum + base * ret;
            k >>= 1;
            if(!k) break;
            sum += base * sum;
            base *= base;
        }
        return ret;
    }

    _mod_matrix transpose() const{
        _mod_matrix ret(m, n);
        for(int i = 0;i < n;i++) for(int j = 0;j < m;j++) ret.at(j, i) = at(i, j);
        return ret;
    }

    friend ostream& operator<<(ostream& out, const _mod_matrix& cur){
        for(int i = 0; i < cur.n; i++){
            for(int j = 0; j < cur.m; j++) out << cur.at(i, j) << " ";
            out << "\n";
        }
        return out;
    }
};

void run(){
    cin >> n; 
    _mod_matrix <1000> a(2, 2), b(2, 1);
    a.set(0, 0, 6); a.set(0, 1, -4); a.set(1, 0, 1);
    a = a.pow(n);

    b.set(0, 0, 6); b.set(1, 0, 2);
    a *= b;

    cout << "Case #" << tc++ << ": ";
    auto ret = a.at(1, 0) - 1;
    if(ret.get_value() / 100 == 0){
        cout << 0;
        if((ret.get_value() % 100) / 10 == 0) cout << 0; 
    }

    cout << ret << "\n";
}

int main() {
    fastio; cin >> t;
    while(t--) run(); 

    return 0;
}