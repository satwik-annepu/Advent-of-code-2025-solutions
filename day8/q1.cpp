#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct DSU {
    vector<int> parent, rnk, compSize;

    DSU(int n) {
        parent.resize(n);
        rnk.assign(n, 0);
        compSize.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);   // path compression
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;

        // union by rank (attach smaller tree under larger one)
        if (rnk[a] < rnk[b]) swap(a, b);

        parent[b] = a;
        compSize[a] += compSize[b];

        if (rnk[a] == rnk[b])
            rnk[a]++;

        return true;
    }

    int size(int x) {
        return compSize[find(x)];
    }
};

struct Point { ll x, y, z; };

int main(int argc, char const *argv[]) {

    vector<Point> pts;
    string line;
    ifstream fin(argv[1]);
    // Read the grid from stdin
    while (getline(fin, line)) {
        ll x,y,z;
        char c1, c2;
        stringstream ss(line);
        ss >> x >> c1 >> y >> c2 >> z;
        pts.push_back({x, y, z});
    }

    ll n = pts.size();

    struct Edge{
        ll d2;
        ll a,b;
    };

    vector<Edge> edges;
    edges.reserve((n*(n-1))/2);

    for(ll i=0;i<n;i++){
        for(ll j=i+1;j<n;j++){
            ll dx = pts[i].x - pts[j].x;
            ll dy = pts[i].y - pts[j].y;
            ll dz = pts[i].z - pts[j].z;
            ll d2 = dx*dx + dy*dy + dz*dz;
            edges.push_back({d2,i,j});
        }
    }

    nth_element(edges.begin(), edges.begin()+1000, edges.end(), [](const Edge &a, const Edge &b){
        return a.d2 < b.d2;
    });

    edges.resize(1000);
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){
        return a.d2 < b.d2;
    });

    DSU dsu(n);
    for(auto &e: edges){
        dsu.unite(e.a, e.b);
    }

    unordered_map<ll,ll> comp_size;
    for(ll i=0;i<n;i++){
        ll root = dsu.find(i);
        comp_size[root]++;
    }

    vector<ll> sizes;
    for(auto &p: comp_size){
        sizes.push_back(p.second);
    }

    sort(sizes.begin(), sizes.end(), greater<ll>());

    ll ans = sizes[0]*sizes[1]*sizes[2];;
    cout << ans << "\n";

    return 0;
}
