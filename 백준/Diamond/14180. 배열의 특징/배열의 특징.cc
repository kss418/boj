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
int a[MAX];

// https://github.com/kss418/template/blob/master/docs/Others.md#convex-hull-trick
class _cht{
public:
    struct line{
        ll a, b; line(){}
        line(ll a, ll b) : a(a), b(b){}
        ll f(ll x) const{ return (ll)((i128)a * x + b); }
    };
private:
    bool is_min = 1; int idx = 0;
    vector<line> v;
    line id_line() const{ return is_min ? line(0, INF) : line(0, MINF); }
    bool chk(const line& a, const line& b, const line& c) const{
        i128 x1 = ((i128)a.b - b.b) * ((i128)c.a - b.a);
        i128 x2 = ((i128)b.b - c.b) * ((i128)b.a - a.a);
        return x1 >= x2;
    }

    bool better(const line& a, const line& b, ll x) const{
        i128 y1 = (i128)a.a * x + a.b, y2 = (i128)b.a * x + b.b;
        return is_min ? y1 <= y2 : y1 >= y2;
    }

    bool better_same(const line& a, const line& b) const{
        return is_min ? a.b <= b.b : a.b >= b.b;
    }
public:
    _cht(bool is_min = 1){ clear(is_min); }
    void clear(bool is_min = 1){ this->is_min = is_min; v.clear(); idx = 0; }

    // 기울기 a: 최소 모드에서는 비증가, 최대 모드에서는 비감소 순서
    void add(line cur){ // O(1) amortized
        if(!v.empty() && v.back().a == cur.a){
            if(!better_same(cur, v.back())) return;
            v.pop_back();
        }
        while(v.size() >= 2 && chk(v[v.size() - 2], v.back(), cur)) v.pop_back();
        v.push_back(cur);
        if(idx >= (int)v.size()) idx = (int)v.size() - 1;
    }

    // x는 비감소 순서
    line query_monotone(ll x){ // O(1) amortized
        if(v.empty()) return id_line();
        while(idx + 1 < (int)v.size() && better(v[idx + 1], v[idx], x)) idx++;
        return v[idx];
    }

    line query(ll x) const{ // O(log n)
        if(v.empty()) return id_line();
        int lo = 0, hi = (int)v.size() - 1;
        while(lo < hi){
            int mid = midpoint(lo, hi);
            if(better(v[mid + 1], v[mid], x)) lo = mid + 1;
            else hi = mid;
        }
        return v[lo];
    }

    ll value(ll x) const{ return query(x).f(x); } // O(log n)
    ll value_monotone(ll x){ return query_monotone(x).f(x); } // O(1) amortized
}; _cht cht(0);

ll pre[MAX], dp[MAX][2], result;
void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++) cin >> a[i], pre[i] = pre[i - 1] + a[i];

    dp[0][1] = MINF;
    cht.add({1, 0});
    for(ll i = 1;i <= n;i++){
        dp[i][0] = dp[i - 1][0] + i * a[i];
        dp[i][1] = dp[i - 1][1] + i * a[i];

        dp[i][1] = max(dp[i][1], cht.value(a[i]) + dp[i - 1][0] + pre[i - 1]);
        cht.add({i + 1, -pre[i]});
    }
    result = dp[n][1];
 
    cht.clear(0); dp[n + 1][1] = MINF;
    for(ll i = n;i >= 1;i--){
        dp[i][0] = dp[i + 1][0] + i * a[i];
        dp[i][1] = dp[i + 1][1] + i * a[i];

        dp[i][1] = max(dp[i][1], cht.value(-a[i]) + dp[i + 1][0] + pre[i]);
        cht.add({-i, -pre[i]});
    }

    cout << max(result, dp[1][1]);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}