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
constexpr ll MAX = 101010; // SET MAX SIZE
constexpr ll MOD = 998244353;

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#linear-sieve
class _ls{
private:
    vector <int> lp, prime, vphi, vmu;
public:
    static constexpr int with_phi = 1, with_mobius = 2;

    _ls() = default;
    _ls(int n, int flag = 0){ build(n, flag); }

    void build(int n, int flag = 0){ // O(n)
        bool do_phi = flag & with_phi, do_mu = flag & with_mobius;
        prime.clear(); vphi.clear(); vmu.clear();
        lp.assign(n + 1, 0);
        if(n >= 3) prime.reserve((int)(n / log((ld)n)) + 10);
        if(do_phi){ vphi.assign(n + 1, 0); if(n >= 1) vphi[1] = 1; }
        if(do_mu){ vmu.assign(n + 1, 0); if(n >= 1) vmu[1] = 1; }

        for(int i = 2;i <= n;i++){
            if(!lp[i]){
                lp[i] = i;
                prime.push_back(i);
                if(do_phi) vphi[i] = i - 1;
                if(do_mu) vmu[i] = -1;
            }

            int least = lp[i];
            for(int p : prime){
                ll x = 1ll * p * i;
                if(x > n) break;
                lp[x] = p;

                if(p == least){
                    if(do_phi) vphi[x] = vphi[i] * p;
                    if(do_mu) vmu[x] = 0;
                    break;
                }
                if(do_phi) vphi[x] = vphi[i] * (p - 1);
                if(do_mu) vmu[x] = -vmu[i];
            }
        }
    }

    const vector<int>& ret() const{ return prime; } // O(1)
    int count() const{ return prime.size(); } // O(1)
    int count(int l, int r) const{ // O(log pi(n))
        if(l > r) return 0;
        return upper_bound(all(prime), r) - lower_bound(all(prime), l);
    }
    template <class F>
    void it_prime(const F& f) const{ for(int p : prime) f(p); } // O(pi(n))
    bool is_prime(int x) const{ x = abs(x); return x >= 2 && lp[x] == x; } // O(1)

    template <class F>
    void it_factor(int x, const F& f) const{ // O(log |x|)
        if(!x) return;
        x = abs(x);
        while(x != 1){
            int p = lp[x], c = 0;
            do{ x /= p; c++; }while(lp[x] == p);
            f(p, c);
        }
    }

    vector <int> factorize(int x) const{ // 소인수분해
        if(!x) return {};
        x = abs(x);
        vector <int> ret;
        while(x != 1){
            ret.push_back(lp[x]);
            x /= lp[x];
        }
        return ret;
    }

    vector <pair<int, int>> factorize_cnt(int x) const{ // p^c 꼴로 소인수분해
        vector <pair<int, int>> ret;
        it_factor(x, [&](int p, int c){ ret.emplace_back(p, c); });
        return ret;
    }

    int divisor_num(int x) const{ // 약수의 개수
        if(!x) return 0;
        int ret = 1;
        it_factor(x, [&](int, int c){ ret *= c + 1; });
        return ret;
    }

    ll divisor_sum(int x) const{ // 약수의 합
        if(!x) return 0;
        ll ret = 1;
        it_factor(x, [&](int p, int c){
            ll sum = 1, cur = 1;
            for(int i = 0;i < c;i++){
                cur *= p;
                sum += cur;
            }
            ret *= sum;
        });
        return ret;
    }

    vector <int> divisor(int x) const{ // 약수 벡터 반환
        if(!x) return {};
        vector <int> ret = {1};
        it_factor(x, [&](int p, int c){
            int mul = 1, sz = ret.size();
            for(int k = 0;k < c;k++){
                mul *= p;
                for(int i = 0;i < sz;i++) ret.push_back(ret[i] * mul);
            }
        });

        sort(all(ret));
        return ret;
    }

    int phi(int x) const{ return x ? vphi[abs(x)] : 0; } // O(1)
    int mobius(int x) const{ return x ? vmu[abs(x)] : 0; } // O(1)
}; _ls ls(MAX);

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#dynamic-modint
class _dynamic_mint{
private:
    using mint = _dynamic_mint;
    using u128 = __uint128_t;
    template <class T> static constexpr bool arg = integral<T> || same_as<T, mint>;
    template <class A, class B> static constexpr bool args = arg<A> && arg<B> && (same_as<A, mint> || same_as<B, mint>);
    static constexpr u64 val(i128 a, u64 mod){ return norm(a, mod); }
    static constexpr u64 val(const mint& a, u64 mod){ assert(a.mod == mod); return a.v; }
    template <class A, class B>
    static constexpr mint cast(const A& a, const B& b){
        if constexpr(same_as<A, mint>) return a;
        else return mint((i128)a, b.mod);
    }
public:
    u64 mod = 1, v = 0;
    constexpr _dynamic_mint() = default;
    template <integral T>
    constexpr _dynamic_mint(T v, u64 mod) : mod(mod), v(norm((i128)v, mod)){}
    constexpr u64 get_mod() const{ return mod; }
    static constexpr u64 norm(i128 x, u64 m){ x %= m; return (u64)(x < 0 ? x + m : x); }
    static constexpr tuple <u64, i128, i128> gcd(u64 a, u64 b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    constexpr mint inv() const{
        assert(v);
        auto [g, x, y] = gcd(v, mod);
        assert(g == 1);
        return mint(x, mod);
    }

    constexpr mint pow(u64 e) const{
        mint a = *this, ret(1, mod);
        while(e){
            if(e & 1) ret *= a;
            a *= a; e >>= 1;
        }
        return ret;
    }

    template <class T> requires arg<T>
    constexpr mint& operator+=(const T& a){
        u64 b = val(a, mod);
        if(v >= mod - b) v -= mod - b;
        else v += b;
        return *this;
    }

    template <class T> requires arg<T>
    constexpr mint& operator-=(const T& a){
        u64 b = val(a, mod);
        if(v < b) v += mod - b;
        else v -= b;
        return *this;
    }

    template <class T> requires arg<T>
    constexpr mint& operator*=(const T& a){ v = (u64)((u128)v * val(a, mod) % mod); return *this; }
    template <class T> requires arg<T>
    constexpr mint& operator/=(const T& a){ return *this *= mint(val(a, mod), mod).inv(); }

    template <class A, class B> requires args<A, B>
    friend constexpr mint operator+(const A& a, const B& b){ return cast(a, b) += b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator-(const A& a, const B& b){ return cast(a, b) -= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator*(const A& a, const B& b){ return cast(a, b) *= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr mint operator/(const A& a, const B& b){ return cast(a, b) /= b; }
    template <class A, class B> requires args<A, B>
    friend constexpr bool operator==(const A& a, const B& b){
        auto l = cast(a, b), r = cast(b, a);
        return l.mod == r.mod && l.v == r.v;
    }

    template <integral T>
    constexpr mint& operator=(T a){ v = norm((i128)a, mod); return *this; }
    constexpr mint operator+() const{ return *this; }
    constexpr mint operator-() const{ auto ret = *this; ret.v = v ? mod - v : 0; return ret; }
    friend ostream& operator<<(ostream& out, const mint& a){ return out << a.v; }
    friend istream& operator>>(istream& in, mint& a){ ll v; if(in >> v) a = v; return in; }
};

void run(){
    ll e, c, p, q; 
    cin >> n >> e >> c; 
    ls.it_prime([&](int prime){
        if(n % prime) return;
        p = prime; q = n / p;
    });

    if(p > q) swap(p, q);
    ll phi = (p - 1) * (q - 1);
    _dynamic_mint v = {e, phi};
    ll d = v.inv().v;

    cout << _dynamic_mint(c, n).pow(d).v;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}