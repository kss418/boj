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
int dp[MAX];

int solve(int cur){
    if(cur < 0) return 0x3f3f3f3f;
    int& ret = dp[cur];
    if(ret != -1) return ret; ret = 0x3f3f3f3f;
    if(!cur) return ret = 0;

    for(auto& i : {1, 2, 5, 7}){
        ret = min(ret, solve(cur - i) + 1);
    }

    return ret;
}
 
void run(){
    cin >> n; memset(dp, -1, sizeof(dp));
    cout << solve(n);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
