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

// https://github.com/kss418/template/blob/master/docs/Automata.md#alphabet
namespace alphabet{
    class lowercase{
    public:
        static constexpr int size = 26;
        static constexpr int encode(unsigned char c){
            return c - 'a';
        }
        static constexpr unsigned char decode(int i){
            return 'a' + i;
        }
    };

    class uppercase{
    public:
        static constexpr int size = 26;
        static constexpr int encode(unsigned char c){
            return c - 'A';
        }
        static constexpr unsigned char decode(int i){
            return 'A' + i;
        }
    };

    class digits{
    public:
        static constexpr int size = 10;
        static constexpr int encode(unsigned char c){
            return c - '0';
        }
        static constexpr unsigned char decode(int i){
            return '0' + i;
        }
    };

    class alnum{
    public:
        static constexpr int size = 62;
        static constexpr int encode(unsigned char c){
            if('0' <= c && c <= '9') return c - '0';
            if('A' <= c && c <= 'Z') return 10 + c - 'A';
            return 36 + c - 'a';
        }
        static constexpr unsigned char decode(int i){
            if(i < 10) return '0' + i;
            if(i < 36) return 'A' + i - 10;
            return 'a' + i - 36;
        }
    };

    class bytes{
    public:
        static constexpr int size = 256;
        static constexpr int encode(unsigned char c){ return c; }
        static constexpr unsigned char decode(int i){
            return static_cast<unsigned char>(i);
        }
    };

    template <class Alphabet, class T = int>
    vector <T> tf(const string& s){ // O(|s|)
        vector <T> ret; ret.reserve(s.size());
        for(unsigned char c : s) ret.push_back(static_cast<T>(Alphabet::encode(c)));
        return ret;
    }
}

// https://github.com/kss418/template/blob/master/docs/Automata.md#trie
template <class Alphabet = alphabet::lowercase>
class _trie{ // 0-based index
public:
    vector <int> num;
private:
    vector <array<int, Alphabet::size>> adj;
    vector <int> cnt, pass;
    int new_node(){
        adj.push_back(array<int, Alphabet::size>{}); cnt.push_back(0); pass.push_back(0);
        num.push_back(0);
        return (int)adj.size() - 1;
    }
public:
    class state{
    private:
        friend class _trie;
        const _trie* owner;
        int idx;
        state(const _trie* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int count() const{ return idx == -1 ? 0 : owner->cnt[idx]; } // O(1)
        int prefix_count() const{ return idx == -1 ? 0 : owner->pass[idx]; } // O(1)
        bool end() const{ return count() > 0; } // O(1)
        bool valid() const{ return id() != -1; } // O(1)
        bool has_child() const{ return prefix_count() > count(); } // O(1)

        state go(unsigned char c) const{ // O(1)
            if(idx < 0 || idx >= (int)owner->adj.size()) return {owner, -1};
            int nxt = owner->adj[idx][Alphabet::encode(c)];
            return {owner, nxt ? nxt : -1};
        }

        template<class F>
        void it_child(const F& f) const{ // O(Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size()) return;
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = owner->adj[idx][c];
                if(nxt && owner->pass[nxt]) f(c, state(owner, nxt));
            }
        }

        template<class F>
        void it_subtree(const F& f) const{ // O(k * Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size() || !owner->pass[idx]) return;
            f(*this);
            it_child([&](int, state nxt){ nxt.it_subtree(f); });
        }
    };

    _trie(){ clear(); } // O(Alphabet::size)
    void clear(){ adj.clear(); cnt.clear(); pass.clear(); new_node(); } // O(Alphabet::size)
    state root() const{ return {this, 0}; } // O(1)

    state get_state(const string& s) const{ auto v = alphabet::tf<Alphabet>(s); return get_state(v); } // O(|s|)
    state get_state(span<const int> v) const{ // O(|v|)
        int cur = 0;
        for(auto& c : v){
            if (!adj[cur][c]) return {this, -1};
            cur = adj[cur][c];
        }
        return {this, cur};
    }

    int size() const{ return pass.empty() ? 0 : pass[0]; } // O(1)
    state insert(const string& s, int idx){ auto v = alphabet::tf<Alphabet>(s); return insert(v, idx); } // O(|s| * Alphabet::size) amortized
    state insert(span<const int> v, int idx){ // O(|v| * Alphabet::size) amortized
        int cur = 0; pass[cur]++;
        for(auto &c : v){
            if(!adj[cur][c]) adj[cur][c] = new_node();
            cur = adj[cur][c]; pass[cur]++;
            num[cur] = idx;
        }
        cnt[cur]++; return {this, cur};
    }

    bool erase(const string& s){ auto v = alphabet::tf<Alphabet>(s); return erase(v); } // O(|s|)
    bool erase(span<const int> v){ // O(|v|)
        int state = get_state(v).id();
        if(state == -1 || !cnt[state]) return 0; 
        int cur = 0; cnt[state]--; pass[cur]--;
        for(auto &c : v){ cur = adj[cur][c]; pass[cur]--; }
        return 1;
    }

    int rank(const string& s) const{ auto v = alphabet::tf<Alphabet>(s); return rank(v); } // O(|s| * Alphabet::size)
    int rank(span<const int> v) const{ // O(|v| * Alphabet::size)
        int ret = 0, cur = 0;
        for(auto& c : v){
            ret += cnt[cur];
            for(int x = 0;x < c;x++){
                int nxt = adj[cur][x];
                if(nxt) ret += pass[nxt];
            }
            int nxt = adj[cur][c];
            if(!nxt) return ret; cur = nxt;
        }
        return ret;
    }

    vector <int> kth(int k) const{ // O(max_len * Alphabet::size)
        if(k <= 0 || k > pass[0]) return {};
        vector <int> ret; int cur = 0;
        while(1){
            if(k <= cnt[cur]) break;
            k -= cnt[cur];
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = adj[cur][c];
                if(!nxt) continue;
                if(pass[nxt] >= k){
                    ret.push_back(c);
                    cur = nxt; break;
                }
                else k -= pass[nxt];
            }
        }
        return ret;
    }
}; _trie te1, te2, tj1, tj2;

bool chk(string& s, const _trie<>& t, const _trie<>& rt, int& i1, int& i2){
    string rs = s;
    reverse(all(rs));

    int cnt = 0;
    auto now = t.root();
    for(auto& i : s){
        now = now.go(i);
        if(!now.valid()) break;
        cnt++; i1 = t.num[now.id()];
    }

    now = rt.root();
    for(auto& i : rs){
        now = now.go(i);
        if(!now.valid()) break;
        cnt++; i2 = rt.num[now.id()];
    }

    return cnt >= s.size();
}

void run(){
    cin >> n;
    for(int i = 1;i <= n;i++){
        cin >> s;
        te1.insert(s, i);
        reverse(all(s));
        te2.insert(s, i);
    }

    cin >> m;
    for(int i = 1;i <= m;i++){
        cin >> s;
        tj1.insert(s, i);
        reverse(all(s));
        tj2.insert(s, i);
    }

    cin >> k;
    while(k--){
        cin >> s;
        for(auto& i : s) i |= 32;

        int i1 = 1, i2 = 1;
        if(chk(s, te1, tj2, i1, i2)){
            cout << "engo " << i1 << " " << i2 << "\n";
        }
        else if(chk(s, tj1, te2, i1, i2)){
            cout << "nihonese " << i1 << " " << i2 << "\n";
        }
        else cout << "unknown" << "\n";
    }   
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
