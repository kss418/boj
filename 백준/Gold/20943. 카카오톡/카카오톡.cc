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
constexpr ll MAX = 501010; // SET MAX SIZE
constexpr ll MOD = 998244353;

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

ll a[MAX], b[MAX], result;
map <pll, ll> mp;

void run(){
    cin >> n;
    for(int i = 1;i <= n;i++){
        ll c; cin >> a[i] >> b[i] >> c;
        if(!a[i]){
            mp[{INF, INF}]++;
            a[i] = b[i] = INF;
        }
        else if(!b[i]){
            mp[{MINF, MINF}]++;
            a[i] = b[i] = MINF;
        }
        else{
            ll g = _gcd::ret(a[i], b[i]);
            a[i] /= g; b[i] /= g;
            if(a[i] < 0) a[i] *= -1, b[i] *= -1;
            mp[{a[i], b[i]}]++;
        }
    }

    for(int i = 1;i <= n;i++){
        result += n - mp[{a[i], b[i]}];
    }

    cout << (result >> 1ll);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
