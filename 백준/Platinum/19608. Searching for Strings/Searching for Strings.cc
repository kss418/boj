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

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#modint
template <u64 mod> requires (mod > 0)
class _mint{
private:
    using mint = _mint;
    using u128 = __uint128_t;
    u64 v;
public:
    constexpr _mint(i128 v = 0) : v(norm(v)){}
    static constexpr u64 get_mod(){ return mod; }
    constexpr u64 get_value() const{ return v; }
    static constexpr u64 norm(i128 x){ x %= mod; return (u64)(x < 0 ? x + mod : x); }
    static constexpr tuple <u64, i128, i128> gcd(u64 a, u64 b){
        if(!b) return {a, 1, 0};
        auto [g, x, y] = gcd(b, a % b);
        return {g, y, x - (a / b) * y};
    }

    constexpr mint inv() const{
        assert(v);
        auto [g, x, y] = gcd(v, mod);
        assert(g == 1);
        return mint(x);
    }

    constexpr mint pow(u64 e) const{
        mint a = *this, ret(1);
        while(e){
            if(e & 1) ret *= a;
            a *= a; e >>= 1;
        }
        return ret;
    }

    constexpr mint& operator+=(const mint& a){
        u64 b = a.v;
        if(v >= mod - b) v -= mod - b;
        else v += b;
        return *this;
    }

    constexpr mint& operator-=(const mint& a){
        u64 b = a.v;
        if(v < b) v += mod - b;
        else v -= b;
        return *this;
    }

    constexpr mint& operator*=(const mint& a){ v = (u64)((u128)v * a.v % mod); return *this; }
    constexpr mint& operator/=(const mint& a){ return *this *= a.inv(); }
    friend constexpr mint operator+(mint a, const mint& b){ return a += b; }
    friend constexpr mint operator-(mint a, const mint& b){ return a -= b; }
    friend constexpr mint operator*(mint a, const mint& b){ return a *= b; }
    friend constexpr mint operator/(mint a, const mint& b){ return a /= b; }
    friend constexpr bool operator==(const mint& a, const mint& b){ return a.v == b.v; }
    constexpr mint operator+() const{ return *this; }
    constexpr mint operator-() const{ auto ret = *this; ret.v = v ? mod - v : 0; return ret; }
    friend ostream& operator<<(ostream& out, const mint& a){ return out << a.v; }
    friend istream& operator>>(istream& in, mint& a){ ll v; if(in >> v) a = v; return in; }
};

// https://github.com/kss418/template/blob/master/docs/Hash.md#hash
template <int mod1 = 1000000007, int mod2 = 1000000009>
class _hash{ // 0-based index
private:
    using pi = pair<int, int>;
    template <int mod>
    class _core{
    public:
        using mint = _mint<mod>;
        vector <int> pw, pre, ipw;
        mint key, inv;
        _core() = default;
        _core(int key) : key(key){ // O(n)
            assert(mod > 1); assert(this->key.get_value() > 0);
            pre.clear(); pw.clear(); ipw.clear();
            pw.push_back(1); ipw.push_back(1); inv = this->key.inv();
        }

        void ensure_pw(int k){
            while((int)pw.size() <= k){
                pw.push_back((mint(pw.back()) * key).get_value());
                ipw.push_back((mint(ipw.back()) * inv).get_value());
            }
        }

        int size() const{ return (int)pre.size(); }
        void push_back(int v){ // O(1)
            mint now = v; ensure_pw(size());
            if(pre.empty()) pre.push_back(now.get_value());
            else pre.push_back((mint(pre.back()) + now * pw[size()]).get_value());
        }

        void pop_back(){ // O(1)
            assert(!pre.empty());
            pre.pop_back();
        }

        ll ret(int l, int r) const{ // O(1)
            mint ret = pre[r];
            if(l > 0) ret -= pre[l - 1];
            ret *= ipw[l];
            return ret.get_value();
        }
    }; pair <_core<mod1>, _core<mod2>> arr;
public:
    _hash(pi key = {911382323, 972663749}){ clear(key); }
    void clear(pi key = {911382323, 972663749}){ // O(1)
        arr.x = {key.x}; arr.y = {key.y};
    }

    void reset(){ arr.x.pre.clear(); arr.y.pre.clear(); }
    void build(string_view s){ // O(n)
        reset();
        for(unsigned char c : s) push_back(c);
    }
    void build(span<const int> v){ // O(n)
        reset();
        for(int value : v) push_back(value);
    }
    void push_back(int v){ arr.x.push_back(v); arr.y.push_back(v); } // O(1)
    void pop_back(){ arr.x.pop_back(); arr.y.pop_back(); } // O(1)
    int size() const{ return arr.x.size(); } // O(1)
    ll ret(int l, int r) const{ // O(1)
        if(l > r) return 0;
        return ((ll)arr.x.ret(l, r) << 32) + arr.y.ret(l, r);
    }

    bool same(int l1, int r1, int l2, int r2) const{ // O(1)
        if(r1 - l1 != r2 - l2) return false;
        if(l1 > r1) return true;
        return arr.x.ret(l1, r1) == arr.x.ret(l2, r2) && arr.y.ret(l1, r1) == arr.y.ret(l2, r2);
    }

    int lcp(int i, int j) const{ // O(log n)
        int lo = 0, hi = size() - max(i, j);
        if(i == j) return hi;
        while(lo < hi){
            int mid = midpoint(hi, lo);
            if(same(i, i + mid - 1, j, j + mid - 1)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }
}; _hash <> h;

string a, b;
_mint <MOD> a1, b1;
constexpr ll MOD2 = 1e9 + 7;
_mint <MOD2> a2, b2;
int cnt[26];
unordered_map <ll, bool> mp;

void run(){
    cin >> a >> b; 
    for(auto& i : a){
        int& now = cnt[i - 'a']; now++;
        if(now != 1) a1 -= _mint<MOD>(i).pow(now - 1);
        a1 += _mint<MOD>(i).pow(now);

        if(now != 1) a2 -= _mint<MOD2>(i).pow(now - 1);
        a2 += _mint<MOD2>(i).pow(now);
    }
    h.build(b);

    memset(cnt, 0, sizeof(cnt));
    for(int i = 0;i < b.size();i++){
        int& now = cnt[b[i] - 'a']; now++;
        if(now != 1) b1 -= _mint<MOD>(b[i]).pow(now - 1);
        b1 += _mint<MOD>(b[i]).pow(now);

        if(now != 1) b2 -= _mint<MOD2>(b[i]).pow(now - 1);
        b2 += _mint<MOD2>(b[i]).pow(now);

        if(i >= a.size()){
            int& now = cnt[b[i - a.size()] - 'a']; now--;

            b1 -= _mint<MOD>(b[i - a.size()]).pow(now + 1);
            if(now) b1 += _mint<MOD>(b[i - a.size()]).pow(now);

            b2 -= _mint<MOD2>(b[i - a.size()]).pow(now + 1);
            if(now) b2 += _mint<MOD2>(b[i - a.size()]).pow(now);
        }

        if(a1 == b1 && a2 == b2){
            mp[h.ret(i - a.size() + 1, i)] = 1;
        }
    }

    cout << mp.size();
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
