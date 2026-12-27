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
int a[MAX], b[MAX], all;
bool flag;

void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++) cin >> a[i];
    for(int i = 1;i <= n;i++){
        cin >> b[i];
        if(b[i]) all += a[i];
        if(!b[i]) flag = 1;
    }

    ll result = 0, mn = 0, sum = 0;
    for(int i = 1;i <= n;i++){
        sum += b[i] ? -a[i] : a[i];
        mn = min(mn, sum);
        result = max(result, sum - mn);
    }

    if(!flag){
        ll mn = INF;
        for(int i = 1;i <= n;i++) mn = min<ll>(mn, a[i]);
        all -= mn;
    }

    cout << all + result;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
