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
constexpr ll MAX = 101; // SET MAX SIZE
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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#frac
template <signed_integral T = i128>
class _frac{
    T p, q;
    template <bool Add, class F>
    _frac& calc(const _frac& a, const F& f){
        T r = a.p, s = a.q; f(r, s);
        if constexpr(Add){
            T g = gcd(q, s);
            T num = p * (s / g) + r * (q / g);
            T h = gcd(num < 0 ? -num : num, g);
            q = (q / g) * (s / h);
            p = num / h;
        }
        else{
            T g = gcd(p < 0 ? -p : p, s);
            T h = gcd(r < 0 ? -r : r, q);
            p = (p / g) * (r / h);
            q = (q / h) * (s / g);
            if(q < 0){ p = -p; q = -q; }
        }
        return *this;
    }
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

    _frac& operator+=(const _frac& a){ return calc<true>(a, [](T&, T&){}); }
    _frac& operator-=(const _frac& a){ return calc<true>(a, [](T& p, T&){ p = -p; }); }
    _frac& operator*=(const _frac& a){ return calc<false>(a, [](T&, T&){}); }
    _frac& operator/=(const _frac& a){
        assert(a.p != 0);
        return calc<false>(a, [](T& p, T& q){ swap(p, q); });
    }

    friend bool operator==(const _frac& a, const _frac& b) = default;
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

// https://github.com/kss418/template/blob/master/docs/Geometry.md#polygon
template <class T = i128>
class _polygon{
public:
    using frac = decltype([]{
        if constexpr(signed_integral<T>) return _frac<T>();
        else return T();
    }());
    using point = _vec<T>;
    enum class location{ outside, boundary, inside };
private:
    vector<point> v;
    static T cross(const point& a, const point& b, const point& c){
        return (b - a).cross(c - a);
    }
    static bool in_box(const point& a, const point& b, const point& p){
        auto [lx, rx] = minmax(a.get_x(), b.get_x());
        auto [ly, ry] = minmax(a.get_y(), b.get_y());
        return lx <= p.get_x() && p.get_x() <= rx && ly <= p.get_y() && p.get_y() <= ry;
    }
public:
    _polygon() = default;
    _polygon(span<const point> arr){ make(arr); }
    _polygon(span<const pll> arr){ make(arr); }

    void clear(){ v.clear(); }
    void make(span<const point> arr){ v.assign(all(arr)); } // O(n)
    void make(span<const pll> arr){ // O(n)
        clear();
        for(const auto& [x, y] : arr) add(x, y);
    }

    int add(const point& p){
        v.push_back(p);
        return size() - 1;
    }
    int add(const T& x, const T& y){ return add({x, y}); }

    int size() const{ return (int)v.size(); }
    const point& operator[](int idx) const{ return v[idx]; }
    const vector<point>& ret() const{ return v; }
    auto begin(){ return v.begin(); }
    auto end(){ return v.end(); }
    auto begin() const{ return v.begin(); }
    auto end() const{ return v.end(); }

    template <class F>
    void it_edge(const F& f) const{ // O(n)
        int n = size();
        for(int i = 0;i < n;i++) f(v[i], v[(i + 1) % n]);
    }

    T signed_area2() const{ // O(n)
        T ret = 0;
        it_edge([&](const point& a, const point& b){
            ret += a.cross(b);
        });
        return ret;
    }

    T area2() const{ // O(n)
        T ret = signed_area2();
        return ret < 0 ? -ret : ret;
    }
    frac area() const{ return frac(area2()) / 2; } // O(n)

    ld perimeter() const{ // O(n)
        ld ret = 0;
        it_edge([&](const point& a, const point& b){
            ret += a.dist(b);
        });
        return ret;
    }

    int orientation() const{ // O(n)
        T ret = signed_area2();
        return (ret > 0) - (ret < 0);
    }

    void normalize(){ // O(n)
        v.erase(unique(all(v)), v.end());
        if(size() > 1 && v.front() == v.back()) v.pop_back();
        int n = size();
        if(n < 3) return;

        vector<point> tmp;
        for(int i = 0;i < n;i++){
            const auto& a = v[i ? i - 1 : n - 1], &b = v[i], &c = v[(i + 1) % n];
            if(cross(a, b, c) == 0 && in_box(a, c, b)) continue;
            tmp.push_back(b);
        }
        v.swap(tmp);
    }

    bool is_convex(bool strict = false) const{ // O(n)
        int n = size(), dir = 0;
        if(n < 3) return false;
        for(int i = 0;i < n;i++){
            T c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
            if(c == 0){
                if(strict) return false;
                continue;
            }

            int cur = c > 0 ? 1 : -1;
            if(dir && dir != cur) return false;
            dir = cur;
        }
        return dir != 0;
    }

    optional<_vec<frac>> centroid() const{ // O(n)
        point ret;
        T sum = 0;
        it_edge([&](const point& a, const point& b){
            T c = a.cross(b);
            ret += (a + b) * c;
            sum += c;
        });

        if(sum == 0) return nullopt;
        return _vec<frac>(ret) / (frac(sum) * 3);
    }

    location locate(const point& p) const{ // O(n)
        int n = size();
        if(n < 3) return location::outside;
        bool inside = false;

        for(int i = 0;i < n;i++){
            const auto& a = v[i];
            const auto& b = v[(i + 1) % n];
            T c = cross(a, b, p);

            if(c == 0 && in_box(a, b, p)){
                return location::boundary;
            }

            if((a.get_y() > p.get_y()) != (b.get_y() > p.get_y()) &&
               (c > 0) == (b.get_y() > a.get_y())){
                inside = !inside;
            }
        }
        return inside ? location::inside : location::outside;
    }

    // 반시계 방향의 엄격한 볼록 다각형
    location locate_convex(const point& p) const{ // O(log n)
        int n = size();
        if(n < 3) return location::outside;
        T l = cross(v[0], v[1], p), r = cross(v[0], v[n - 1], p);
        if(l < 0 || r > 0) return location::outside;

        if(l == 0) return in_box(v[0], v[1], p) ? location::boundary : location::outside;
        if(r == 0) return in_box(v[0], v[n - 1], p) ? location::boundary : location::outside;

        int lo = 1, hi = n - 2;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(cross(v[0], v[mid], p) >= 0) lo = mid;
            else hi = mid - 1;
        }

        T c = cross(v[lo], v[lo + 1], p);
        if(c > 0) return location::inside;
        return c < 0 ? location::outside : location::boundary;
    }

    bool contains(const point& p) const{ // O(n)
        return locate(p) != location::outside;
    }

    bool contains_convex(const point& p) const{ // O(log n)
        return locate_convex(p) != location::outside;
    }

    T boundary_count() const requires signed_integral<T>{ // O(n log M)
        T ret = 0;
        it_edge([&](const point& a, const point& b){
            auto d = b - a;
            ret += gcd(d.get_x(), d.get_y());
        });
        return ret;
    }

    T interior_count() const requires signed_integral<T>{ // O(n log M)
        return (area2() - boundary_count() + 2) / 2;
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
            auto [l1, r1] = minmax(a, b);
            auto [l2, r2] = minmax(ot.a, ot.b);
            const auto& l = max(l1, l2), &r = min(r1, r2);
            if(r < l) return kind::none;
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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#angle_sort
namespace _angle_sort{
    template <class T = i128>
    auto cmp(_vec<T> center = {}, bool is_clock = false){
        return [=](_vec<T> a, _vec<T> b){
            a -= center; b -= center;
            auto half = [=](const _vec<T>& p){
                const auto& x = p.get_x();
                const auto& y = p.get_y();
                if(x == 0 && y == 0) return -1;
                return ((is_clock ? y < 0 : y > 0) || (y == 0 && x > 0)) ? 0 : 1;
            };

            int ha = half(a), hb = half(b);
            if(ha != hb) return ha < hb;
            T c = a.cross(b);
            if(c != 0) return is_clock ? c < 0 : c > 0;
            return a < _vec<T>() ? b < a : a < b;
        };
    }

    template <ranges::random_access_range R>
    requires requires(R& arr){ ranges::sort(arr, cmp(*ranges::begin(arr))); }
    void sort(R&& arr, ranges::range_value_t<R> center = {}, bool is_clock = false){ // O(n log n)
        ranges::sort(arr, cmp(center, is_clock));
    }

    template <class T = i128>
    bool is_same(_vec<T> a, _vec<T> b, _vec<T> center = {}){
        a -= center; b -= center;
        return a.cross(b) == 0 && a.dot(b) > 0;
    }
}

// https://github.com/kss418/template/blob/master/docs/Geometry.md#ch
template <class T = i128>
class _ch{
public:
    using point = _vec<T>;
private:
    vector <point> arr;
    T cross(int a, int b, int c) const{ return (arr[b] - arr[a]).cross(arr[c] - arr[a]); }
protected:
    vector <point> p;
    vector <int> st;
public:
    _ch() = default;
    _ch(span<const point> v){ make(v); }

    void clear(){ arr.clear(); st.clear(); p.clear(); } // O(n)
    void make(span<const point> v){ // O(n)
        arr.assign(all(v));
        st.clear(); p.clear();
    }

    int add(const T& x, const T& y){ return add({x, y}); }
    int add(const point& a){
        arr.push_back(a);
        return (int)arr.size() - 1;
    }

    void build(){ // O(n log n)
        st.clear(); p.clear();
        vector <int> v(arr.size());
        iota(all(v), 0);
        sort(all(v), [&](int a, int b){
            return tie(arr[a], a) < tie(arr[b], b);
        });
        v.erase(unique(all(v), [&](int a, int b){
            return arr[a] == arr[b];
        }), v.end());

        if(v.empty()) return;
        auto push = [&](int cur, int base){
            while((int)st.size() > base && cross(st[st.size() - 2], st.back(), cur) <= 0) st.pop_back();
            st.push_back(cur);
        };

        for(int i : v) push(i, 1);
        int sz = st.size();
        for(int i = (int)v.size() - 2;i >= 0;i--) push(v[i], sz);
        if(st.size() > 1) st.pop_back();

        for(int i : st) p.push_back(arr[i]);
    }

    const vector <point>& ret() const{ return p; } // O(1)
    const vector <int>& idx() const{ return st; } // O(1)
};

using poly = _polygon<_frac<>>;
poly a, b, c;
void run(){
    cin >> n >> m;   
    for(int i = 1;i <= n;i++){
        ll x, y; cin >> x >> y;
        a.add({x, y});
    }

    for(int i = 1;i <= m;i++){
        ll x, y; cin >> x >> y;
        b.add({x, y});
    }

    a.it_edge([&](auto a1, auto a2){
        b.it_edge([&](auto b1, auto b2){
            _segment<_frac<>> as = {a1, a2}, bs = {b1, b2};
            auto ret = as.intersect(bs);
            if(!ret.intersects()) return;
            c.add(ret.l); c.add(ret.r);
        });
    });

    for(auto& i : a) if(b.contains(i)) c.add(i);
    for(auto& i : b) if(a.contains(i)) c.add(i);

    if(!c.ret().empty()){
        auto point = c.ret()[0];
        _angle_sort::sort(c, point); c.normalize();
    }

    _ch <_frac<>> ch(c.ret());
    ch.build();
    c.make(ch.ret());
    
    cout << setprecision(15) << c.area().to_ld();
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}