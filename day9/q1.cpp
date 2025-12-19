#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char* argv[]) {

    vector<pair<ll,ll>> points;

    ifstream fin(argv[1]);
    string line;
    while (getline(fin, line)) {
        size_t comma_pos = line.find(',');
        ll x = stoll(line.substr(0, comma_pos));
        ll y = stoll(line.substr(comma_pos + 1));
        points.push_back({x, y});
    }

    ll max_area = 0;
    ll size = points.size();
    pair<ll,ll> max_point1, max_point2;
    for (ll i = 0; i < size; i++) {
        for(ll j = i+1; j < size; j++){
            ll area =(points[i].first - points[j].first+1) * (points[i].second - points[j].second+1);
            if (area < 0) area = -area;
            if(area > max_area){
                max_area = area;
                max_point1 = points[i];
                max_point2 = points[j];
            }
        }
    }
    cout<<"Points: ("<<max_point1.first<<","<<max_point1.second<<") and ("<<max_point2.first<<","<<max_point2.second<<")"<<endl;
    cout<<max_area<<endl;
    return 0;
}
