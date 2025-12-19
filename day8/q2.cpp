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
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;

        if (rnk[a] < rnk[b]) swap(a, b);

        parent[b] = a;
        compSize[a] += compSize[b];

        if (rnk[a] == rnk[b])
            rnk[a]++;

        return true;
    }
};

struct Point { ll x, y, z; };

int main(int argc, char const *argv[]){

    vector<Point> pts;
    string line;
    ifstream fin(argv[1]);
    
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

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){
        return a.d2 < b.d2;
    });

    DSU dsu(n);
    int components = n;
    ll lastA = -1;
    ll lastB = -1;
    for(const auto &edge : edges){
        if(dsu.unite(edge.a, edge.b)){
            components--;
            if(components == 1){
                lastA = edge.a;
                lastB = edge.b;
                break;
            }
        }
    }

    ll ans = pts[lastA].x * pts[lastB].x;

    cout<<ans<<"\n";

    return 0;
}