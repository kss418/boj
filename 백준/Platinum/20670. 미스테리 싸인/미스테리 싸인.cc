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
    enum class kind{ none = 0, touch = 1, cross = 2, overlap = 3 };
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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#inter
namespace _inter{
    enum class location{ outside, boundary, inside };
    inline location locate(span<const pll> p, pll now){ // O(n)
        ll sz = p.size();
        if(sz < 3) return location::outside;
        bool inside = 0;
        for(ll i = 0;i < sz;i++){
            auto a = p[i], b = p[(i + 1) % sz];
            if(_li::on_segment(a, b, now)) return location::boundary;
            if((a.y > now.y) != (b.y > now.y) && (_li::ccw(a, b, now) > 0) == (b.y > a.y)) inside = !inside;
        }
        return inside ? location::inside : location::outside;
    }

    inline location locate_convex(span<const pll> p, pll now){ // O(log n)
        int sz = p.size();
        if(sz < 3) return location::outside;
        int l = _ccw::ret(p[0], p[1], now), r = _ccw::ret(p[0], p[sz - 1], now);
        if(l == -1 || r == 1) return location::outside;

        if(!l) return _li::on_segment(p[0], p[1], now) ? location::boundary : location::outside;
        if(!r) return _li::on_segment(p[0], p[sz - 1], now) ? location::boundary : location::outside;

        int lo = 1, hi = sz - 2;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(_ccw::ret(p[0], p[mid], now) >= 0) lo = mid;
            else hi = mid - 1;
        }

        int side = _ccw::ret(p[lo], p[lo + 1], now);
        if(side == 1) return location::inside;
        return side < 0 ? location::outside : location::boundary;
    }

    inline bool ret(span<const pll> p, pll now){ return locate(p, now) != location::outside; } // O(n)
    inline bool ret_convex(span<const pll> p, pll now){ return locate_convex(p, now) != location::outside; } // O(log n)
}

vector <pll> a, b;
void run(){
    cin >> n >> m >> k; 
    for(int i = 1;i <= n;i++){
        ll x, y; cin >> x >> y;
        a.push_back({x, y});
    }

    for(int i = 1;i <= m;i++){
        ll x, y; cin >> x >> y;
        b.push_back({x, y});
    }

    int result = 0;
    for(int i = 1;i <= k;i++){
        ll x, y; cin >> x >> y;
        bool outa = !_inter::ret_convex(a, {x, y});
        bool inb = _inter::ret_convex(b, {x, y});
        result += outa || inb;
    }

    if(result) cout << result;
    else cout << "YES";
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}