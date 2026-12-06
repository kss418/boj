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

template <signed_integral T = i128>
class _frac{
private:
    T p, q;
public:
    _frac(T p = 0, T q = 1){ set(p, q); }
    void set(T p, T q){
        assert(q);
        if(q < 0){ p = -p; q = -q; }
        if(!p){ this->p = 0; this->q = 1; return; }
        T g = gcd(p < 0 ? -p : p, q);
        this->p = p / g; this->q = q / g;
    }

    T num() const{ return p; }
    T den() const{ return q; }
    ld to_ld() const{ return (ld)p / (ld)q; }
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
    friend bool operator==(const _frac& a, T b){ return a.q == 1 && a.p == b; }
    friend auto operator<=>(const _frac& a, const _frac& b){ return a.p * b.q <=> b.p * a.q; }

    friend _frac operator+(_frac a, const _frac& b){ return a += b; }
    friend _frac operator-(_frac a, const _frac& b){ return a -= b; }
    friend _frac operator*(_frac a, const _frac& b){ return a *= b; }
    friend _frac operator/(_frac a, const _frac& b){ return a /= b; }
};

// https://github.com/kss418/template/blob/master/docs/Others.md#gauss-jordan-elimination
template <signed_integral T = i128>
class _gauss{
public:
    using F = _frac<T>;
    enum class state{ inconsistent, unique, multiple };
    class result{
    public:
        state status;
        vector <F> value;
        bool inconsistent() const{ return status == state::inconsistent; } // O(1)
        bool unique() const{ return status == state::unique; } // O(1)
        bool multiple() const{ return status == state::multiple; } // O(1)
        const vector <F>& get_value() const{ return value; } // O(1)
    };
private:
    int m; result ans{};
    vector <vector<F>> arr;
public:
    _gauss(int n = 0, int m = 0){ clear(n, m); }
    void clear(int n, int m){
        this->m = m; ans = {};
        arr.assign(n, vector<F>(m + 1));
    }

    void make(span<const span<const F>> v){
        m = v.empty() ? 0 : (int)v.front().size() - 1;
        arr.clear(); ans = {};
        arr.reserve(v.size());
        for(auto row : v){
            arr.emplace_back(all(row));
        }
    }

    void set_a(int cy, int cx, const F& v){ arr[cy][cx] = v; } // O(1)
    void set_b(int cy, const F& v){ arr[cy][m] = v; } // O(1)

    void build(){ // O(n * m * min(n, m)) fraction operations
        auto tmp = arr;
        int n = tmp.size(), cy = 0;
        vector <int> pos(m, -1);

        for(int cx = 0;cx < m && cy < n;cx++){
            int p = cy;
            while(p < n && !tmp[p][cx].num()) p++;
            if(p == n) continue;

            swap(tmp[p], tmp[cy]);
            F pivot = tmp[cy][cx];
            for(int j = cx;j <= m;j++) tmp[cy][j] /= pivot;

            for(int i = 0;i < n;i++){
                if(i == cy || !tmp[i][cx].num()) continue;
                F v = tmp[i][cx];
                for(int j = cx;j <= m;j++) tmp[i][j] -= v * tmp[cy][j];
            }
            pos[cx] = cy++;
        }

        ans = {cy == m ? state::unique : state::multiple, vector<F>(m)};
        for(int i = cy;i < n;i++){
            if(!tmp[i][m].num()) continue;
            ans.status = state::inconsistent;
            return;
        }

        for(int i = 0;i < m;i++){
            if(pos[i] != -1) ans.value[i] = tmp[pos[i]][m];
        }
    }

    const result& ret() const{ return ans; } // O(1)
};

void run(){
    cin >> n;
    _gauss<> gauss(n, n);
    for(int i = 0;i < n;i++){
        for(int j = 0;j < n;j++){
            int v; cin >> v;
            gauss.set_a(i, j, v);
        }

        int v; cin >> v;
        gauss.set_b(i, v);
    }
    
    gauss.build();
    const auto& ans = gauss.ret().get_value();
    for(int i = 0;i < n;i++) cout << (ll)ans[i].num() << " ";
}

int main() {
    fastio; // cin >> t;
    while(t--) run();

    return 0;
}
