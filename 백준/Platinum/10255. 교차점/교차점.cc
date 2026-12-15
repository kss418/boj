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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#frac
template <signed_integral T = i128>
class _frac{
private:
    T p, q;
public:
    template <integral A = T, integral B = T>
    _frac(A p = 0, B q = 1){ set(p, q); }

    template <integral A, integral B>
    void set(A a, B b){
        T p = a, q = b;
        assert(q);
        if(q < 0){ p = -p; q = -q; }
        if(!p){ this->p = 0; this->q = 1; return; }
        T g = gcd(p < 0 ? -p : p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
    explicit operator ld() const{ return to_ld(); }
    T floor() const{ return p / q - (p % q < 0); }
    T ceil() const{ return p / q + (p % q > 0); }

    _frac operator-() const{ return _frac(-p, q); }
    _frac inv() const{ assert(p != 0); return _frac(q, p); }

    _frac pow(u64 k) const{ // O(log k)
        _frac ret(1), a = *this;
        while(k){
            if(k & 1) ret *= a;
            k >>= 1;
            if(k) a *= a;
        }
        return ret;
    }

    _frac& operator+=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) + a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator-=(const _frac& a){
        T g = gcd(q, a.q);
        T num = p * (a.q / g) - a.p * (q / g);
        T h = gcd(num < 0 ? -num : num, g);
        T den = (q / g) * (a.q / h);
        p = num / h; q = den;
        return *this;
    }

    _frac& operator*=(const _frac& a){
        T g = gcd(p < 0 ? -p : p, a.q), h = gcd(a.p < 0 ? -a.p : a.p, q);
        T num = (p / g) * (a.p / h), den = (q / h) * (a.q / g);
        p = num; q = den;
        return *this;
    }

    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        T g = gcd(p < 0 ? -p : p, a.p < 0 ? -a.p : a.p), h = gcd(q, a.q);
        T num = (p / g) * (a.q / h), den = (q / h) * (a.p / g);
        if(den < 0){ num = -num; den = -den; }
        p = num; q = den;
        return *this;
    }

    friend bool operator==(const _frac& a, const _frac& b) = default;
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#segment
template <class T = i128>
class _segment{
public:
    using frac = decltype([]{
        if constexpr(signed_integral<T>) return _frac<T>();
        else return T();
    }());
    using point = _vec<T>; using exact = _vec<frac>;
    enum class kind{ none, touch, cross, overlap };
    class result{
    public:
        kind type = kind::none; exact l, r;
        bool intersects() const{ return type != kind::none; }
        bool touches() const{ return type == kind::touch; }
        bool proper() const{ return type == kind::cross; }
        bool overlaps() const{ return type == kind::overlap; }
    };
private:
    point a, b;
    static bool less(const point& a, const point& b){
        if(a.get_x() != b.get_x()) return a.get_x() < b.get_x();
        return a.get_y() < b.get_y();
    }

    int side(const point& p) const{
        T c = direction().cross(p - a);
        return (c > 0) - (c < 0);
    }

    kind classify(const _segment& ot, result* out) const{
        int a1 = side(ot.a), a2 = side(ot.b);
        if(a1 * a2 > 0) return kind::none;
        int b1 = ot.side(a), b2 = ot.side(b);
        if(b1 * b2 > 0) return kind::none;

        if(!a1 && !a2 && !b1 && !b2){
            auto [l1, r1] = minmax(a, b, less);
            auto [l2, r2] = minmax(ot.a, ot.b, less);
            const auto& l = max(l1, l2, less), &r = min(r1, r2, less);
            if(less(r, l)) return kind::none;
            if(out){ out->l = exact(l); out->r = exact(r); }
            return l == r ? kind::touch : kind::overlap;
        }

        if(!a1 || !a2 || !b1 || !b2){
            if(out){
                const auto& p = !a1 ? ot.a : !a2 ? ot.b : !b1 ? a : b;
                out->l = out->r = exact(p);
            }
            return kind::touch;
        }

        if(out){
            auto u = direction(), v = ot.direction();
            frac t = frac((ot.a - a).cross(v)) / u.cross(v);
            out->l = out->r = exact(a) + exact(u) * t;
        }
        return kind::cross;
    }
public:
    _segment() = default;
    _segment(const point& a, const point& b) : a(a), b(b){}
    const point& start() const{ return a; }
    const point& end() const{ return b; }

    point direction() const{ return b - a; }
    exact midpoint() const{ return exact(a + b) / 2; }
    T length2() const{ return a.dist2(b); }
    ld length() const{ return a.dist(b); }

    template <class U = T> requires (same_as<U, T> || same_as<U, frac>)
    bool contains(const _vec<U>& p) const{
        auto [lx, rx] = minmax(a.get_x(), b.get_x());
        auto [ly, ry] = minmax(a.get_y(), b.get_y());
        if(p.get_x() < lx || p.get_x() > rx || p.get_y() < ly || p.get_y() > ry) return false;
        return _vec<U>(direction()).cross(p - _vec<U>(a)) == 0;
    }

    exact project(const point& p) const{
        auto v = direction();
        T d2 = v.norm2();
        if(d2 == 0) return exact(a);
        T t = (p - a).dot(v);
        if(t <= 0) return exact(a);
        if(t >= d2) return exact(b);
        return exact(a) + exact(v) * (frac(t) / d2);
    }

    frac dist2(const point& p) const{
        auto v = direction(), w = p - a;
        T t = w.dot(v);
        if(t <= 0) return w.norm2();
        T d2 = v.norm2();
        if(t >= d2) return b.dist2(p);

        frac c = v.cross(w);
        return c * (c / d2);
    }

    ld dist(const point& p) const{ return sqrtl((ld)dist2(p)); }

    kind relation(const _segment& ot) const{ return classify(ot, nullptr); }
    bool intersects(const _segment& ot) const{ return relation(ot) != kind::none; }

    result intersect(const _segment& ot) const{
        result ret;
        ret.type = classify(ot, &ret);
        return ret;
    }

    frac dist2(const _segment& ot) const{
        if(intersects(ot)) return 0;
        return min({dist2(ot.a), dist2(ot.b), ot.dist2(a), ot.dist2(b)});
    }

    ld dist(const _segment& ot) const{ return sqrtl((ld)dist2(ot)); }
};
using segment = _segment<_frac<>>;

void run(){
    vector <segment> arr;
    ll x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    arr.push_back({{x1, y1}, {x2, y1}});
    arr.push_back({{x1, y1}, {x1, y2}});
    arr.push_back({{x2, y2}, {x2, y1}});
    arr.push_back({{x2, y2}, {x1, y2}});

    cin >> x1 >> y1 >> x2 >> y2;
    segment v = {{x1, y1}, {x2, y2}};

    bool flag = 0;
    for(auto& i : arr) if(v.intersect(i).overlaps()) flag = 1;

    if(flag){ cout << 4 << "\n"; return; }

    map <_vec<_frac<>>, bool> mp;
    for(auto& i : arr){
        auto ret = v.intersect(i);
        if(!ret.intersects()) continue;
        mp[ret.l] = mp[ret.r] = 1;
    }
 
    cout << mp.size() << "\n";
}

int main() {
    fastio; cin >> t;
    while(t--) run(); 

    return 0;
}