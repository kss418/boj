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
constexpr ll MAX = 20101; // SET MAX SIZE
constexpr ll MOD = 998244353;
int cnt[MAX];
ll result;

struct query{
    ll x, y1, y2, f;
    bool operator < (const query& ot) const{
        if(x != ot.x) return x < ot.x;
        if(f != ot.f) return f < ot.f;
        if(y1 != ot.y1) return y1 < ot.y1;
        return y2 < ot.y2;
    }
}; vector <query> q;

void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++){
        ll x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        if(y1 > y2) swap(y1, y2);
        if(x1 > x2) swap(x1, x2);
        q.push_back({x1, y1, y2 - 1, 0});
        q.push_back({x2, y1, y2 - 1, 1});
    }

    sort(all(q)); int pre = -1;
    for(auto& [x, y1, y2, f] : q){
        if(pre != x){
            int all = 0;
            for(int i = -10001;i <= 10000;i++){
                bool cur = cnt[i + 10005];
                bool nxt = cnt[i + 10006];
                all += cur ^ nxt;
            }
            result += all * (x - pre);
        }

        for(int i = y1;i <= y2;i++){
            cnt[i + 10005] += f ? -1 : 1;
            if(!f && cnt[i + 10005] == 1) result += 2;
        }

        pre = x;
    }

    cout << result;
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
