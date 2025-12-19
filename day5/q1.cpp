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
    ll total_count = 0;
    while(getline(fin, line)) {
        if(line.empty()) break;
        total_count++;
        ll x = stoll(line);
        ll left = 0;
        ll right = merged.size()-1;
        bool is_fresh = false;
        while(left <= right){
            ll mid = (left + right)/2;
            //cout<< "Checking " << x << " against " << merged[mid].first << "-" << merged[mid].second << "\n";
            if(merged[mid].first > x) right = mid-1;
            else if(merged[mid].second < x) left = mid+1;
            else {
                is_fresh = true;
                break;
            }
        }
        if(is_fresh){
          fresh_count++;
          //cout<< x << "\n";
        } 
    }
    cout<< total_count << "\n";
    cout << fresh_count << "\n";
    return 0;
}
