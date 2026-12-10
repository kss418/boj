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

// https://github.com/kss418/template/blob/master/docs/Graph.md#bcc
class _bcc{
private:
    using edge = pair<int, int>;
    bool base;
    int n, cnt;
    vector<edge> edges;
    vector<vector<int>> adj, block_edges, memberships, vertices;
    vector<int> points, mn, seq, num;
    vector<int> bridges, component, mark;
    stack<int> st;

    void make_block(int last){
        int cid = block_edges.size();
        block_edges.emplace_back(); vertices.emplace_back();
        while(true){
            int id = st.top(); st.pop();
            auto [s, e] = edges[id];
            block_edges.back().push_back(id); component[id] = cid;
            for(int v : {s, e}) if(mark[v] != cid){
                mark[v] = cid; vertices.back().push_back(v); memberships[v].push_back(cid);
            }
            if(id == last) break;
        }
    }

    void dfs(int cur, int pre = -1){
        seq[cur] = mn[cur] = ++cnt;
        num[cur] = pre == -1 ? 0 : 1;
        for(int id : adj[cur]){
            if(id == pre) continue;
            auto [s, e] = edges[id]; int nxt = s == cur ? e : s;
            if(seq[nxt]){
                mn[cur] = min(mn[cur], seq[nxt]);
                if(seq[nxt] < seq[cur]) st.push(id);
                continue;
            }

            st.push(id); dfs(nxt, id);
            mn[cur] = min(mn[cur], mn[nxt]);
            if(mn[nxt] > seq[cur]) bridges.push_back(id);
            if(mn[nxt] >= seq[cur]){ num[cur]++; make_block(id); }
        }
        if(num[cur] > 1) points.push_back(cur);
    }
public:
    _bcc(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    int add(int s, int e){ // O(1)
        int id = edges.size(); edges.push_back({s, e});
        adj[s].push_back(id); adj[e].push_back(id); return id;
    }

    void clear(int n, bool base = 1){ // O(n + m)
        this->n = n; this->base = base;
        adj.assign(n + 1, {}); edges.clear(); clear();
    }
    void clear(){ // O(n + m)
        seq.assign(n + 1, 0); mn.assign(n + 1, 0); num.assign(n + 1, 0); cnt = 0;
        mark.assign(n + 1, -1); component.assign(edges.size(), -1); memberships.assign(n + 1, {});
        while(!st.empty()) st.pop();
        points.clear(); bridges.clear(); block_edges.clear(); vertices.clear();
    }

    void build(){ // O(n + m)
        clear();
        for(int i = base;i <= n;i++) if(!seq[i]) dfs(i);
    }
    bool is_cut(int v) const{ return num[v] > 1; } // O(1)
    int split_count(int v) const{ return num[v]; } // O(1)
    const edge& get_edge(int id) const{ return edges[id]; } // O(1)
    int edge_block(int id) const{ return component[id]; } // O(1)
    int block_count() const{ return block_edges.size(); } // O(1)
    const vector<int>& vertex_blocks(int v) const{ return memberships[v]; } // O(1)

    template <class F>
    void it_point(const F& f) const{ // O(points.size())
        for(int v : points) f(v);
    }

    template <class F>
    void it_bridge_id(const F& f) const{ // O(bridges.size())
        for(int id : bridges) f(id);
    }

    template <class F>
    void it_block_edge(int cid, const F& f) const{ // O(block_edges[cid].size())
        for(int id : block_edges[cid]) f(id);
    }

    template <class F>
    void it_block_vertex(int cid, const F& f) const{ // O(vertices[cid].size())
        for(int v : vertices[cid]) f(v);
    }
}; _bcc bcc;

int ce[MAX], cv[MAX];
void run(){
    cin >> n >> m; bcc = {n, 1};
    while(m--){
        int s, e; cin >> s >> e;
        bcc.add(s, e);
    }
    bcc.build();

    bool flag = 1;
    for(int i = 0;i < bcc.block_count();i++){
        int cnt = 0;
        bcc.it_block_edge(i, [&](int id){
            auto e = bcc.get_edge(id);
            ce[e.x]++; ce[e.y]++; cnt++;
        });

        if(cnt != 1){
            bcc.it_block_vertex(i, [&](int v){
                cv[v]++;
            });

            bcc.it_block_edge(i, [&](int id){
                auto e = bcc.get_edge(id);
                if(ce[e.x] != 2 || ce[e.y] != 2) flag = 0;
            });
        }

        bcc.it_block_edge(i, [&](int id){
            auto e = bcc.get_edge(id);
            ce[e.x]--; ce[e.y]--;
        });
    }

    for(int i = 1;i <= n;i++) flag &= (cv[i] <= 1);
    cout << (flag ? "Cactus" : "Not cactus");
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}
