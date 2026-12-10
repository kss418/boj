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

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#pollard-rho
class _pr{
private:
    using u128 = __uint128_t;
    mt19937_64 rnd;
    static constexpr u64 small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    static constexpr u64 mul_mod(u64 a, u64 b, u64 mod){ return (u128)a * b % mod; }
    static constexpr u64 pow_mod(u64 a, u64 b, u64 mod){
        u64 ret = 1; a %= mod;
        while(b){
            if(b & 1) ret = mul_mod(a, ret, mod);
            a = mul_mod(a, a, mod);
            b >>= 1ll;
        }
        return ret;
    }

    static constexpr u64 f(u64 x, u64 c, u64 mod){ return ((u128)x * x + c) % mod; }

    u64 pollard(u64 n){
        for(u64 p : small_primes) if(n % p == 0) return p;
        uniform_int_distribution<u64> rx(2, n - 2), rc(1, n - 1);
        auto diff = [](u64 a, u64 b){ return a > b ? a - b : b - a; };

        while(1){
            u64 b = rx(rnd), c = rc(rnd), g = 1;
            for(u64 len = 1;g == 1;len *= 2){
                u64 a = b;
                for(u64 i = 0;i < len && g == 1;){
                    u64 start = b, product = 1, cnt = min<u64>(128, len - i);
                    for(u64 j = 0;j < cnt;j++){
                        b = f(b, c, n);
                        product = mul_mod(product, diff(a, b), n);
                    }
                    g = gcd(product, n);
                    if(g == n){
                        do{
                            start = f(start, c, n);
                            g = gcd(diff(a, start), n);
                        }while(g == 1);
                    }
                    i += cnt;
                }
            }
            if(g != n) return g;
        }
    }

    void dnc(u64 n, vector<u64>& ret){
        if(n == 1) return;
        if(is_prime(n)){
            ret.push_back(n);
            return;
        }

        u64 p = pollard(n);
        dnc(p, ret); dnc(n / p, ret);
    }
public:
    _pr() : rnd((u64)chrono::steady_clock::now().time_since_epoch().count()){}

    static constexpr bool is_prime(u64 n){
        if(n < 2) return 0;
        for(u64 i : small_primes){
            if(n == i) return 1;
            if(n % i == 0) return 0;
        }

        u64 d = n - 1, s = 0;
        while((d & 1) == 0) d >>= 1ll, ++s;

        auto chk = [&](u64 a) -> bool{
            if(a % n == 0) return 0;
            u64 x = pow_mod(a, d, n);
            if(x == 1 || x == n - 1) return 0;
            for(u64 r = 1;r < s;r++){
                x = mul_mod(x, x, n);
                if(x == n - 1) return 0;
            }
            return 1;
        };

        for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
            if (chk(a)) return 0;
        }
        return 1;
    }

    vector <u64> factorize(u64 n){ // Expected O(n^(1/4))
        if(n <= 1) return {};
        vector<u64> ret;
        dnc(n, ret);
        sort(all(ret));
        return ret;
    }

    vector <pair<u64, int>> factorize_cnt(u64 n){ // Expected O(n^(1/4))
        auto f = factorize(n);
        vector<pair<u64, int>> ret;
        for(u64& p : f){
            if(ret.empty() || ret.back().x != p) ret.push_back({p, 1});
            else ret.back().y++;
        }
        return ret;
    }

    u64 phi(u64 n){ return n > 1 ? phi(factorize_cnt(n)) : 0; }
    static constexpr u64 phi(span<const pair<u64, int>> fc){ // O(sum of exponents)
        u64 ret = 1;
        for(auto [p, c] : fc){
            ret *= p - 1;
            for(int i = 1;i < c;i++) ret *= p;
        }
        return ret;
    }

    int mobius(u64 n){ return n <= 1 ? (int)n : mobius(factorize_cnt(n)); }
    static constexpr int mobius(span<const pair<u64, int>> fc){ // O(fc.size())
        for(auto [p, c] : fc) if(c >= 2) return 0;
        return fc.size() % 2 ? -1 : 1;
    }

    int divisor_num(u64 n){ return n ? divisor_num(factorize_cnt(n)) : 0; }
    static constexpr int divisor_num(span<const pair<u64, int>> fc){ // O(fc.size())
        int ret = 1;
        for(auto [p, c] : fc) ret *= c + 1;
        return ret;
    }

    u128 divisor_sum(u64 n){ return n ? divisor_sum(factorize_cnt(n)) : 0; }
    static constexpr u128 divisor_sum(span<const pair<u64, int>> fc){ // O(sum of exponents)
        u128 ret = 1;
        for(auto [p, c] : fc){
            u128 now = 1, cur = 1;
            for(int i = 0;i < c;i++){
                cur *= p;
                now += cur;
            }
            ret *= now;
        }
        return ret;
    }
}; _pr pr;

void run(){
    cin >> n;
    cout << pr.phi(n) + (n % 2 == 0 ? pr.phi(n / 2) : 0) << "\n";
}

int main() {
    fastio; cin >> t;
    while(t--) run(); 

    return 0;
}
