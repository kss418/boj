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
constexpr ll MAX = 1010101; // SET MAX SIZE
constexpr ll MOD = 998244353;

char dp[MAX];
char solve(int cur){
    if(cur >= n) return 0;
    char& ret = dp[cur];
    if(ret != -1) return ret; ret = 0;
    if(s[cur] == '#') return ret;
    if(cur == n - 1) return ret = 1;

    ret = max(ret, solve(cur + 1));
    ret = max(ret, solve(cur + m));
    return ret;
}

void run(){
    cin >> n >> m >> s; memset(dp, -1, sizeof(dp));
    cout << (solve(0) ? "YES" : "NO");
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
