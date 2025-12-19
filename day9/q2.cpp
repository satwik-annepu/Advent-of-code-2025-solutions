#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " inputfile\n";
        return 1;
    }
    vector<pair<ll,ll>> pts;
    ifstream fin(argv[1]);
    if (!fin) {
        cerr << "Cannot open file\n";
        return 1;
    }
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        size_t comma_pos = line.find(',');
        ll x = stoll(line.substr(0, comma_pos));
        ll y = stoll(line.substr(comma_pos + 1));
        pts.emplace_back(x, y);
    }

    int n = (int)pts.size();
    if (n < 2) {
        cout << 0 << '\n';
        return 0;
    }

    // Build sorted unique Y coordinates (vertex y's)
    vector<ll> ys;
    ys.reserve(n);
    for (auto &p : pts) ys.push_back(p.second);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = (int)ys.size();
    if (m < 2) {
        cout << 0 << '\n';
        return 0;
    }

    // Precompute slab intervals: for each slab between ys[i] and ys[i+1],
    // compute horizontal intersections at sample y = (ys[i]+ys[i+1])/2.0
    vector<vector<pair<ll,ll>>> slabs(m-1);
    for (int i = 0; i < m-1; ++i) {
        double sample_y = (ys[i] + ys[i+1]) / 2.0;
        vector<ll> inter_x;
        for (int e = 0; e < n; ++e) {
            auto [x1,y1] = pts[e];
            auto [x2,y2] = pts[(e+1)%n];
            if (x1 == x2) {
                double ymin = min(y1,y2);
                double ymax = max(y1,y2);
                if (sample_y > ymin && sample_y < ymax) {
                    inter_x.push_back(x1);
                }
            }
        }
        sort(inter_x.begin(), inter_x.end());
        // pair them into intervals [x[i], x[i+1])
        for (size_t k = 0; k + 1 < inter_x.size(); k += 2) {
            ll L = inter_x[k];
            ll R = inter_x[k+1];
            if (L < R) slabs[i].emplace_back(L, R);
        }
    }

    // Map Y value to its index in ys
    unordered_map<ll,int> y_idx;
    y_idx.reserve(m*2);
    for (int i = 0; i < m; ++i) y_idx[ys[i]] = i;

    ll best_area = 0;
    pair<ll,ll> best_p1, best_p2;

    // For each pair of red points as opposite corners
    for (int i = 0; i < n; ++i) {
        for (int j = i+1; j < n; ++j) {
            ll x1 = pts[i].first, y1 = pts[i].second;
            ll x2 = pts[j].first, y2 = pts[j].second;
            if (x1 == x2 || y1 == y2) continue; // need non-zero area
            ll xl = min(x1,x2), xr = max(x1,x2);
            ll yb = min(y1,y2), yt = max(y1,y2);
            int iyb = y_idx[yb];
            int iyt = y_idx[yt];
            int slab_start = iyb;
            int slab_end = iyt - 1;
            if (slab_end < slab_start) continue;
            bool ok = true;
            for (int s = slab_start; s <= slab_end; ++s) {
                // check if any interval in slabs[s] fully covers [xl, xr]
                bool covered = false;
                for (auto &seg : slabs[s]) {
                    if (seg.first <= xl && seg.second > xr) { covered = true; break; }
                }
                if (!covered) { ok = false; break; }
            }
            if (ok) {
                ll area = (xr - xl + 1) * (yt - yb + 1);
                if (area > best_area) {
                    best_area = area;
                    best_p1 = {x1,y1}; best_p2 = {x2,y2};
                }
            }
        }
    }

    if (best_area > 0) {
        cout << "Points: (" << best_p1.first << "," << best_p1.second << ") and (" << best_p2.first << "," << best_p2.second << ")\n";
    }
    cout << best_area << '\n';
    return 0;
}
