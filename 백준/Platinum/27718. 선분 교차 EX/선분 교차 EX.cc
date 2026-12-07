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
constexpr ll MAX = 2010; // SET MAX SIZE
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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#li
namespace _li{
    enum class kind{ none, touch, cross, overlap };
    struct result{
        kind type = kind::none;
        bool intersects() const{ return type != kind::none; }
        bool touches() const{ return type == kind::touch; }
        bool proper() const{ return type == kind::cross; }
        bool overlaps() const{ return type == kind::overlap; }
    };

    inline int ccw(const pll& v1, const pll& v2, const pll& v3){ return _ccw::ret(v1, v2, v3); } // O(1)

    // 점이 선분 위에 있는지 판정 (끝점과 점 선분 포함)
    inline bool on_segment(pll a, pll b, pll p){ // O(1)
        return !ccw(a, b, p) && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
            && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
    }
    inline bool on_segment(pair<pll, pll> a, pll p){ return on_segment(a.x, a.y, p); } // O(1)

    inline result intersect(pll av1, pll av2, pll bv1, pll bv2){ // O(1)
        int a1 = ccw(av1, av2, bv1), a2 = ccw(av1, av2, bv2);
        int b1 = ccw(bv1, bv2, av1), b2 = ccw(bv1, bv2, av2);
        if(!a1 && !a2 && !b1 && !b2){
            if(av1 > av2) swap(av1, av2);
            if(bv1 > bv2) swap(bv1, bv2);
            pll l = max(av1, bv1), r = min(av2, bv2);
            if(l > r) return {kind::none};
            return {l == r ? kind::touch : kind::overlap};
        }

        int ac = a1 * a2, bc = b1 * b2;
        if(ac > 0 || bc > 0) return {kind::none};
        return {ac < 0 && bc < 0 ? kind::cross : kind::touch};
    }
    inline result intersect(pair<pll, pll> a, pair<pll, pll> b){ return intersect(a.x, a.y, b.x, b.y); } // O(1)
}

pair <pll, pll> arr[MAX];
void run(){
    cin >> n;
    for(int i = 1;i <= n;i++){
        cin >> arr[i].x.x >> arr[i].x.y;
        cin >> arr[i].y.x >> arr[i].y.y;
    }

    for(int i = 1;i <= n;i++){
        for(int j = 1;j <= n;j++){
            auto ret = _li::intersect(arr[i], arr[j]);
            if(!ret.intersects()) cout << 0;
            else if(ret.touches()) cout << 1;
            else if(ret.proper()) cout << 2;
            else cout << 3;
        }
        cout << "\n";
    }
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
