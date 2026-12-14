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
    bool operator==(const _vec& v) const = default;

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

    void reverse(){ std::reverse(all(v)); } // O(n)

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


// https://github.com/kss418/template/blob/master/docs/Others.md#real-binary-search
class _fbs{
private:
    template <bool R, class F>
    static constexpr ld bisect(ld l, ld r, const F& f, int iter){
        for(int i = 0;i < iter;i++){
            ld mid = midpoint(l, r);
            if(bool(f(mid)) == R) l = mid;
            else r = mid;
        }
        return l;
    }
public:
    template <class F>
    static constexpr ld max_right(ld l, ld r, const F& f, int iter = 80){
        return bisect<true>(l, r, f, iter);
    }

    template <class F>
    static constexpr ld min_left(ld l, ld r, const F& f, int iter = 80){
        return bisect<false>(l, r, f, iter);
    }
};

_polygon<ld> arr[MAX];
ll a[MAX][2], b[MAX][2], c[MAX][2];
bool v[MAX];
void run(){
    cin >> n >> m; 
    for(int i = 1;i <= n;i++){
        ll sz; cin >> sz;
        for(int j = 1;j <= sz;j++){
            ll x, y; cin >> x >> y;
            arr[i].add({x, y});
        }
    }

    for(int i = 1;i <= m;i++){
        for(int j = 0;j < 2;j++) cin >> a[i][j] >> b[i][j] >> c[i][j];
    }

    auto f = [&](ld now){
        ld mul = tanl(now * numbers::pi_v<ld> / 180);
        int all = 0;
        for(int i = 1;i <= n;i++) v[i] = 0;

        for(int i = 1;i <= m;i++){
            _vec<ld> st = {a[i][0], b[i][0]}, en = {a[i][1], b[i][1]};
            _vec<ld> cur = {st, en};
            auto p = cur.perp().unit();

            _polygon<ld> poly;
            poly.add(st + p * (mul * c[i][0]));
            poly.add(st - p * (mul * c[i][0]));
            poly.add(en - p * (mul * c[i][1]));
            poly.add(en + p * (mul * c[i][1]));

            for(int i = 1;i <= n;i++){
                bool flag = 1;
                if(v[i]) continue;
                for(auto& j : arr[i]) flag &= poly.contains(j);
                if(!flag) continue;
                v[i] = 1; all++;
            }
        }

        return all == n;
    };
    
    if(!f(90 - 1e-9)) cout << "impossible";
    else cout << setprecision(15) << _fbs::min_left(0, 90 - 1e-9, f);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}