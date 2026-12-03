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

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#gcd
namespace _gcd{
    constexpr tll build(ll a, ll b){ // O(log max(|a|, |b|))
        i128 g = a, r = b, x = 1, y = 0, nx = 0, ny = 1;
        while(r){
            i128 q = g / r, tmp = g % r;
            g = r; r = tmp;
            tmp = x - q * nx; x = nx; nx = tmp;
            tmp = y - q * ny; y = ny; ny = tmp;
        }
        if(g < 0){ g = -g; x = -x; y = -y; }
        return {(ll)g, (ll)x, (ll)y};
    }

    constexpr ll ret(ll a, ll b){ // O(log max(|a|, |b|))
        i128 x = a, y = b;
        while(y){ i128 tmp = x % y; x = y; y = tmp; }
        return (ll)(x < 0 ? -x : x);
    }

    constexpr ll inv(ll a, ll mod){ // O(log mod)
        auto [g, x, y] = build(a, mod);
        if(g != 1) return -1;
        x %= mod;
        return x < 0 ? x + mod : x;
    }

    constexpr optional<pll> solve(ll a, ll b, ll mod){ // O(log mod)
        auto [g, x, y] = build(a, mod);
        if(b % g) return nullopt;
        ll period = mod / g;
        i128 value = (i128)x * (b / g) % period;
        if(value < 0) value += period;
        return pll{(ll)value, period};
    }
}

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#crt
class _crt{
public:
    enum class state{ known, inconsistent };
    class result{
    public:
        state status;
        ll value, mod;
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        ll get_value() const{ return value; } // O(1)
        ll get_mod() const{ return mod; } // O(1)
    };

    vector <_dynamic_mint> arr;
private:
    result ans = {state::known, 0, 1};
    static tll gcd(ll a, ll b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    static result merge(const result& a, const _dynamic_mint& b){
        auto [g, cx, cy] = gcd(a.mod, (ll)b.mod);
        ll diff = (ll)b.v - a.value;
        if(diff % g) return {state::inconsistent, 0, 0};
        i128 mod = (i128)a.mod / g * b.mod;
        ll m = b.mod / g, k = (ll)((i128)(diff / g) * cx % m);
        if(k < 0) k += m;
        ll v = (ll)((i128)a.value + (i128)a.mod * k);
        return {state::known, v, (ll)mod};
    }
public:
    void add(ll a, ll m){ arr.emplace_back(a, m); } // O(1) amortized
    void add(pll a){ arr.emplace_back(a.x, a.y); } // O(1) amortized
    void add(const _dynamic_mint& a){ arr.push_back(a); } // O(1) amortized
    void clear(){ arr.clear(); ans = {state::known, 0, 1}; } // O(n)

    void build(){ // O(n log M)
        ans = {state::known, 0, 1};
        for(const auto& i : arr){
            ans = merge(ans, i);
            if(ans.status != state::known) break;
        }
    }

    const result& ret() const{ return ans; } // O(1)
}; _crt crt;

ll a, r;
void op(ll now){
    if(r == 1){
        crt.add(a * n % now, now);
        return;
    }

    _dynamic_mint v(r, now * (r - 1));
    ll sum = (v.pow(n) - 1).v;
    sum /= r - 1;
    
    crt.add((a * sum) % now, now);
}

void run(){
    ll mod; cin >> a >> r >> n >> mod;

    ll tmp = mod;
    for(ll i = 2;i * i <= mod;i++){
        ll now = 1;
        while(tmp % i == 0){
            tmp /= i;
            now *= i;
        }

        if(now == 1) continue;
        op(now);
    }
    if(tmp != 1) op(tmp);

    crt.build();
    cout << crt.ret().get_value();
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}