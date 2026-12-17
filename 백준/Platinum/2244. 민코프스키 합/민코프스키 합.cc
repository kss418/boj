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

    friend istream& operator>>(istream& in, _vec& v){
        if constexpr(same_as<T, i128>){
            ll x, y;
            if(in >> x >> y) v = {x, y};
            return in;
        }
        else return in >> v.x >> v.y;
    }

    friend ostream& operator<<(ostream& out, const _vec& v){
        if constexpr(same_as<T, i128>) return out << (ll)v.x << ' ' << (ll)v.y;
        else return out << v.x << ' ' << v.y;
    }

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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#polygon
template <class T = i128>
class _polygon{
public:
    using point = _vec<T>;
    enum class location{ outside, boundary, inside };
protected:
    vector<point> v;
    location locate_fan(const point& p, int lo, int hi) const{ // O(log n)
        if(lo >= hi) return location::outside;
        const auto& a = v[0];
        T l = a.cross(v[lo], p), r = a.cross(v[hi], p);
        if(l < 0 || r > 0) return location::outside;
        if(l == 0) return p.in_box(a, v[lo]) ? location::boundary : location::outside;
        if(r == 0) return p.in_box(a, v[hi]) ? location::boundary : location::outside;

        while(lo + 1 < hi){
            int mid = midpoint(lo, hi);
            if(a.cross(v[mid], p) >= 0) lo = mid;
            else hi = mid;
        }

        T c = v[lo].cross(v[hi], p);
        if(c == 0) return location::boundary;
        return c > 0 ? location::inside : location::outside;
    }
private:
    template <class R>
    R accumulate_area2(_vec<R>* moment = nullptr) const{ // O(n)
        if(size() < 3) return 0;
        _vec<R> base(v[0]), prev = _vec<R>(v[1]) - base;
        R sum = 0;
        for(int i = 2;i < size();i++){
            auto cur = _vec<R>(v[i]) - base;
            R c = prev.cross(cur);
            sum += c;
            if(moment) *moment += (prev + cur) * c;
            prev = cur;
        }
        return sum;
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
        it_edge([&](const point& a, const point& b){ ret += a.cross(b); });
        return ret;
    }

    T area2() const{ // O(n)
        T ret = signed_area2();
        return ret < 0 ? -ret : ret;
    }

    template <class R = ld>
    R area() const{ // O(n)
        R sum = accumulate_area2<R>();
        return (sum < 0 ? -sum : sum) / 2;
    }

    ld perimeter() const{ // O(n)
        ld ret = 0;
        it_edge([&](const point& a, const point& b){ ret += a.dist(b); });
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
            if(a.cross(b, c) == 0 && b.in_box(a, c)) continue;
            tmp.push_back(b);
        }
        v.swap(tmp);
    }

    template <class R = ld>
    optional<_vec<R>> centroid() const{ // O(n)
        _vec<R> moment;
        R sum = accumulate_area2(&moment);
        if(sum == 0) return nullopt;
        return _vec<R>(v[0]) + moment / (sum * 3);
    }

    location locate(const point& p) const{ // O(n)
        int n = size();
        if(n < 3) return location::outside;
        bool inside = false;

        for(int i = 0;i < n;i++){
            const auto& a = v[i], &b = v[(i + 1) % n];
            T c = a.cross(b, p);
            if(c == 0 && p.in_box(a, b)) return location::boundary;
            bool above = b.get_y() > p.get_y();
            if(above != (a.get_y() > p.get_y()) && (c > 0) == above) inside = !inside;
        }
        return inside ? location::inside : location::outside;
    }

    // 반시계 방향의 엄격한 볼록 다각형
    location locate_convex(const point& p) const{ return locate_fan(p, 1, size() - 1); } // O(log n)
    bool contains(const point& p) const{ return locate(p) != location::outside; } // O(n)
    bool contains_convex(const point& p) const{ return locate_convex(p) != location::outside; } // O(log n)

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

// https://github.com/kss418/template/blob/master/docs/Geometry.md#ch
template <class T = i128>
class _ch : public _polygon<T>{
public:
    using point = _vec<T>;
    using typename _polygon<T>::location;
private:
    using _polygon<T>::normalize;
    vector <point> arr;
    int first = 1, last = 0;
protected:
    using _polygon<T>::v;
    vector <int> st;
public:
    _ch() = default;
    _ch(span<const point> a){ make(a); }

    void clear(){ arr.clear(); st.clear(); v.clear(); } // O(n)
    void make(span<const point> a){ // O(n)
        arr.assign(all(a));
        st.clear(); v.clear();
    }

    int add(const T& x, const T& y){ return add({x, y}); }
    int add(const point& a){
        arr.push_back(a);
        return (int)arr.size() - 1;
    }

    void build(bool keep = false){ // O(n log n)
        st.clear(); v.clear();
        vector <int> ord(arr.size());
        iota(all(ord), 0);
        ranges::sort(ord, {}, [&](int i){ return pair<const point&, int>{arr[i], i}; });
        auto tail = ranges::unique(ord, {}, [&](int i) -> const point& { return arr[i]; });
        ord.erase(all(tail));

        auto push = [&](int cur, int base){
            while((int)st.size() > base){
                T turn = arr[st[st.size() - 2]].cross(arr[st.back()], arr[cur]);
                if(turn > 0 || (keep && turn == 0)) break;
                st.pop_back();
            }
            st.push_back(cur);
        };

        for(int i : ord) push(i, 1);
        int sz = st.size();
        for(int i = (int)ord.size() - 2;i >= 0;i--) push(ord[i], sz);
        if(st.size() > 1) st.pop_back();

        if(st.size() > ord.size()) st.resize(ord.size());
        for(int i : st) v.push_back(arr[i]);

        first = 1; last = (int)v.size() - 1;
        if(!keep) return;
        while(first < last && v[0].cross(v[first], v[first + 1]) == 0) first++;
        while(first < last && v[0].cross(v[last], v[last - 1]) == 0) last--;
    }

    auto begin() const{ return v.begin(); }
    auto end() const{ return v.end(); }

    location locate(const point& p) const{ return this->locate_fan(p, first, last); } // O(log n)
    bool contains(const point& p) const{ return locate(p) != location::outside; } // O(log n)
    location locate_convex(const point& p) const{ return locate(p); } // O(log n)
    bool contains_convex(const point& p) const{ return contains(p); } // O(log n)
    const vector <int>& idx() const{ return st; } // O(1)
};

vector <_vec<>> a, b;
_ch <> ch;
void run(){
    cin >> n >> m; 
    for(int i = 1;i <= n;i++){
        _vec<> tmp; cin >> tmp;
        a.push_back(tmp);
    }

    for(int i = 1;i <= m;i++){
        _vec<> tmp; cin >> tmp;
        b.push_back(tmp);
    }

    for(auto& i : a){
        for(auto& j : b) ch.add(i + j);
    }

    ch.build();
    cout << ch.size() << "\n";
    for(auto& i : ch) cout << i << "\n";
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
