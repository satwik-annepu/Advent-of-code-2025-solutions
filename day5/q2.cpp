#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char const *argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin) {
        cerr << "Error opening file.\n";
        return 1;
    }

    vector<pair<ll,ll>> ranges;

    string line;
    while(getline(fin, line)) {
        if(line.empty()) break;
        size_t pos = line.find("-");
        ll start = stoll(line.substr(0, pos));
        ll end = stoll(line.substr(pos + 1));
        ranges.push_back({start, end});
    }

    vector<pair<ll,ll>> merged;
    sort(ranges.begin(), ranges.end());
    merged.push_back(ranges[0]);
    for(size_t i=1; i<ranges.size(); i++) {
        //cout<< ranges[i].first << " " << ranges[i].second << "\n";
        if(ranges[i].first <= merged.back().second+1) {
            merged.back().second = max(merged.back().second, ranges[i].second);
        } else {
            merged.push_back(ranges[i]);
        }
    }
    cout<<ranges.size()<<"\n";
    cout<<merged.size()<<"\n";
    ll fresh_count = 0;

    for( auto &p : merged ) {
        fresh_count += (p.second - p.first + 1);
    }

    cout<< fresh_count << "\n";

    return 0;
}
