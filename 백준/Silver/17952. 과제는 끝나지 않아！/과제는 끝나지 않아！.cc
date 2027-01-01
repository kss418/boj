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
stack <pair<int, int>> stk;
ll result;

void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++){
        int op; cin >> op;
        if(op == 1){
            int a, b; cin >> a >> b;
            stk.push({a, b});
        }

        if(stk.empty()) continue;
        auto top = stk.top(); stk.pop();
        if(top.y == 1) result += top.x;
        else stk.push({top.x, top.y - 1});
    }

    cout << result;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
