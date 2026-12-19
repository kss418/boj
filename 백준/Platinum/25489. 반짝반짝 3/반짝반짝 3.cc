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
ld a[MAX], sum[MAX], result;
vector <int> adj[MAX];
int p[MAX], sn[MAX];
bool leaf[MAX];

void dfs(int cur = 1, int pre = -1){
    bool flag = 1;
    for(auto& nxt : adj[cur]){
        if(nxt == pre) continue;
        dfs(nxt, cur); flag = 0;
        p[nxt] = cur; sn[cur]++;
        sum[cur] += a[nxt];
    }

    result += sn[cur] * a[cur] + sum[cur];
    result -= 2 * a[cur] * sum[cur];
}

void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++) cin >> a[i], result += a[i];
    for(int i = 1;i < n;i++){
        int s, e; cin >> s >> e;
        adj[s].push_back(e);
        adj[e].push_back(s);
    }
    dfs();

    cout << setprecision(15);
    cout << result << "\n";

    cin >> m;
    while(m--){
        int idx; ld v; cin >> idx >> v;
        ld d = v - a[idx]; a[idx] = v;
        
        result += d;
        result += sn[idx] * d;
        result -= 2 * d * sum[idx];

        if(idx != 1){
            result += d;
            result -= 2 * a[p[idx]] * d;
            sum[p[idx]] += d;
        }

        cout << result << "\n";
    }
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
