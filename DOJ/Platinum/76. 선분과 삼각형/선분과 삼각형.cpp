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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#vec
template <class T = i128>
class _vec{
private:
    T x, y;
public:
    _vec() : x(0), y(0){}
    _vec(T x, T y) : x(x), y(y){}
    _vec(pair<T, T> p) : _vec(p.x, p.y){}
    _vec(pair<T, T> a, pair<T, T> b) : _vec(b.x - a.x, b.y - a.y){}

    template <class U>
    explicit _vec(const _vec<U>& v) : x((T)v.get_x()), y((T)v.get_y()){}

    const T& get_x() const{ return x; }
    const T& get_y() const{ return y; }

    operator pair<T, T>() const{ return {x, y}; }

    _vec& operator+=(const _vec& v){ x += v.x; y += v.y; return *this; }
    _vec& operator-=(const _vec& v){ x -= v.x; y -= v.y; return *this; }
    _vec& operator*=(T k){ x *= k; y *= k; return *this; }
    _vec& operator/=(T k){ x /= k; y /= k; return *this; }

    friend _vec operator+(_vec a, const _vec& b){ return a += b; }
    friend _vec operator-(_vec a, const _vec& b){ return a -= b; }
    friend _vec operator*(_vec a, T k){ return a *= k; }
    friend _vec operator*(T k, _vec a){ return a *= k; }
    friend _vec operator/(_vec a, T k){ return a /= k; }

    _vec operator-() const{ return {-x, -y}; }
    auto operator<=>(const _vec& v) const = default;

    T dot(const _vec& v) const{ return x * v.x + y * v.y; }
    T cross(const _vec& v) const{ return x * v.y - y * v.x; }
    T cross(const _vec& b, const _vec& c) const{ return (b - *this).cross(c - *this); }

    template <class U = T>
    bool in_box(const _vec<U>& a, const _vec<U>& b) const{
        auto [lx, rx] = minmax(a.get_x(), b.get_x());
        auto [ly, ry] = minmax(a.get_y(), b.get_y());
        return lx <= x && x <= rx && ly <= y && y <= ry;
    }

    T norm2() const{ return dot(*this); }
    ld norm() const{ return hypotl((ld)x, (ld)y); }

    T dist2(const _vec& v) const{ return (*this - v).norm2(); }
    ld dist(const _vec& v) const{ return (*this - v).norm(); }

    _vec<ld> unit() const{
        ld len = norm();
        if(!len) return {};
        return _vec<ld>(*this) / len;
    }

    _vec reduce() const requires signed_integral<T>{
        T g = gcd(x, y);
        return g ? *this / g : _vec();
    }

    _vec perp() const{ return {-y, x}; }

    _vec<ld> rotate(ld rad) const{
        ld cs = cosl(rad), sn = sinl(rad);
        return {(ld)x * cs - (ld)y * sn, (ld)x * sn + (ld)y * cs};
    }

    ld angle() const{ return atan2l((ld)y, (ld)x); }
    ld angle(const _vec& v) const{ return fabsl(signed_angle(v)); }
    ld signed_angle(const _vec& v) const{ return atan2l((ld)cross(v), (ld)dot(v)); }

    bool parallel(const _vec& v) const{ return cross(v) == 0; }
    bool orthogonal(const _vec& v) const{ return dot(v) == 0; }

    _vec project(const _vec& v) const requires (!integral<T>){
        T d = v.norm2();
        if(d == 0) return {};
        return v * (dot(v) / d);
    }
};

struct node{
    _vec <> v;
    bool f; int idx;
}; vector <node> tmp;
vector <_vec<>> arr;
ll pre_p[MAX], pre_q[MAX], nxt_q[MAX];
ll all[2], cnt[2], result[4];

void clear(){
    for(int i = 0;i <= n;i++) pre_p[i] = pre_q[i] = nxt_q[i] = 0;
    all[0] = all[1] = cnt[0] = cnt[1] = 0;
    arr.clear(); tmp.clear();
    for(int i = 0;i < 4;i++) result[i] = 0;
}

void run(){
    cin >> n; clear();
    _vec <> p, q; ll a, b;
    cin >> a >> b; p = {a, b};
    cin >> a >> b; q = {a, b};
    
    for(int i = 1;i <= n;i++){
        ll x, y; cin >> x >> y;
        arr.push_back({x, y});
    }

    for(int i = 0;i < n;i++){
        auto v = arr[i];
        auto flip = p.cross(q, v) > 0;
        if(flip) v -= 2 * (v - p);
        all[flip]++;
        tmp.push_back({v, flip, i});
    }

    sort(all(tmp), [&](node& a, node& b){
        return p.cross(a.v, b.v) < 0; 
    });

    for(auto& [v, f, idx] : tmp){
        pre_p[idx] = f ? all[0] - cnt[0] : cnt[1];
        cnt[f]++;
    }

    tmp.clear(); cnt[0] = cnt[1] = 0;
    for(int i = 0;i < n;i++){
        auto v = arr[i];
        auto flip = p.cross(q, v) > 0;
        if(flip) v -= 2 * (v - q);
        tmp.push_back({v, flip, i});
    }

    sort(all(tmp), [&](node& a, node& b){
        return q.cross(a.v, b.v) < 0; 
    });

    for(auto& [v, f, idx] : tmp){
        ll l = f ? all[0] - cnt[0] : cnt[1];
        pre_q[idx] = l - pre_p[idx];
        nxt_q[idx] = all[f ^ 1] - l;
        cnt[f]++;
    }

    for(int i = 0;i < n;i++){
        result[0] += pre_p[i] * nxt_q[i];
        result[1] += pre_q[i] * (pre_p[i] + nxt_q[i]);
        result[2] += pre_q[i] * (pre_q[i] - 1) / 2;
    }

    result[3] = n * (n - 1) * (n - 2) / 6;
    result[3] -= result[0] + result[1] + result[2];

    for(int i = 0;i < 4;i++) cout << result[i] << " ";
    cout << "\n";
}

int main() {
    fastio; cin >> t;
    while(t--) run(); 

    return 0;
}
