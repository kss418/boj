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
constexpr ll MAX = 1010; // SET MAX SIZE
constexpr ll MOD = 998244353;

// https://github.com/kss418/template/blob/master/docs/Geometry.md#ccw
namespace _ccw{
    inline i128 cross(pll v1, pll v2, pll v3){ // O(1)
        i128 num = ((i128)v2.x - v1.x) * ((i128)v3.y - v1.y);
        num -= ((i128)v3.x - v1.x) * ((i128)v2.y - v1.y);
        return num;
    }

    inline i128 cross(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){ // O(1)
        return cross({x1, y1}, {x2, y2}, {x3, y3});
    }

    inline int ret(pll v1, pll v2, pll v3){ // O(1)
        i128 num = cross(v1, v2, v3);
        return (num > 0) - (num < 0);
    }

    inline int ret(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){ // O(1)
        return ret({x1, y1}, {x2, y2}, {x3, y3});
    }
}

// https://github.com/kss418/template/blob/master/docs/Geometry.md#ch
class _ch{
public:
    class node{
    public:
        ll x, y, idx;
        node(pll a, ll idx) : node(a.x, a.y, idx) {};
        node(ll x, ll y, ll idx) : x(x), y(y), idx(idx){}
        operator pll() const{ return { x, y }; }
    };
private:
    vector <node> arr, st;
    vector <pll> p; ll cnt = 0;
public:
    _ch() {}

    i128 dist2(pll v1, pll v2) const{
        i128 dx = (i128)v1.x - v2.x, dy = (i128)v1.y - v2.y;
        return dx * dx + dy * dy;
    }

    ll ccw(pll v1, pll v2, pll v3){ return _ccw::ret(v1, v2, v3); } // O(1)

    void clear(){ // O(n)
        arr.clear(); st.clear(); p.clear(); cnt = 0;
    }

    void make(span<const pll> v){ // O(n)
        arr.clear(); cnt = 0;
        for(const auto& i : v) add(i);
        st.clear(); p.clear();
    }

    ll add(ll a, ll b){ return add({a, b}); }
    ll add(pll a){ arr.push_back({a, cnt}); return cnt++; }

    void build(){ // O(n log n)
        st.clear(); p.clear();
        auto v = arr;
        sort(all(v), [&](const node& a, const node& b){
            return tie(a.x, a.y, a.idx) < tie(b.x, b.y, b.idx);
        });
        v.erase(unique(all(v), [&](const node& a, const node& b){
            return a.x == b.x && a.y == b.y;
        }), v.end());
        if(v.empty()) return;
        for(const auto& i : v){
            while(st.size() >= 2 && ccw(st[st.size() - 2], st.back(), i) <= 0) st.pop_back();
            st.push_back(i);
        }
        ll sz = st.size();
        for(ll i = (ll)v.size() - 2;i >= 0;i--){
            while(st.size() > sz && ccw(st[st.size() - 2], st.back(), v[i]) <= 0) st.pop_back();
            st.push_back(v[i]);
        }
        if(st.size() > 1) st.pop_back();
        for(const auto& i : st) p.push_back(i);
    }

    const vector <pll>& ret() const{ return p; } // O(1)
    const vector <node>& idx() const{ return st; } // O(1)
}; _ch ch;

vector <pll> arr;
int use[MAX], org[MAX];
void run(){
    cin >> n; 
    for(int i = 1;i <= n;i++){
        ll x, y; cin >> x >> y;
        arr.push_back({x, y});
    }    

    int now = 0;
    while(1){
        ch.clear(); now++;
        int cnt = 0;
        for(int i = 0;i < n;i++){
            if(use[i]) continue;
            ch.add(arr[i]);
            org[cnt++] = i;
        }
        ch.build();

        auto ret = ch.idx();
        if(ret.size() <= 2) break;
        for(auto& [x, y, idx] : ret) use[org[idx]] = now;
    }

    for(int i = 0;i < n;i++) cout << use[i] << " ";
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}