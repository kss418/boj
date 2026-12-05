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
constexpr ll MAX = 303; // SET MAX SIZE
constexpr ll MOD = 1e9 + 7;
ll dp[2][1 << 18];

ll num(ll v){
    return v % (1 << (m + 1));
}

void run(){
    cin >> n >> m;
    if(m > n) swap(n, m); 
    
    dp[0][0] = 1;
    for(int i = 0;i < n;i++){
        for(int j = 0;j < m;j++){
            ll nxt = (i * m + j + 1) % 2;
            ll cur = nxt ^ 1;
            for(int k = 0;k < (1 << (m + 1));k++) dp[nxt][k] = 0;

            for(int k = 0;k < (1 << (m + 1));k++){
                dp[nxt][num(k << 1)] += dp[cur][k];
                dp[nxt][num(k << 1)] %= MOD;

                if(!j || !(k & 1) || !(k & (1 << m - 1)) || !(k & (1 << m))){
                    dp[nxt][num((k << 1) | 1)] += dp[cur][k];
                    dp[nxt][num((k << 1) | 1)] %= MOD;
                }
            }
        }
    }

    ll result = 0;
    for(int i = 0;i < (1 << (m + 1));i++){
        result += dp[(n * m) % 2][i];
        result %= MOD;
    }

    cout << result;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}