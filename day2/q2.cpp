#include<bits/stdc++.h>
using namespace std;

bool is_invalid(long long n){
    string s = to_string(n);
    size_t L = s.size();
    if (L < 2) return false; 

    // Try all possible block lengths d that divide L
    for (long long d = 1; d <= L / 2; ++d) {
        if (L % d != 0) continue;      // block length must divide total length
        string block = s.substr(0, d);
        int times = L / d;
        string t;
        t.reserve(L);
        for (int i = 0; i < times; ++i) t += block;
        if (t == s) return true;       // s is block repeated 'times' times
    }
    return false;
}

int main(int argc, char const *argv[]){
    ifstream fin(argv[1]);
    string data;
    vector<pair<long long, long long>> v;
    getline(fin, data);
    string token;
    for(char ch : data){
        if(ch==','){
            size_t pos = token.find('-');
            long long a = stoll(token.substr(0, pos));
            long long b = stoll(token.substr(pos+1));
            v.push_back({a, b});
            token.clear();
        }
        else token.push_back(ch);
    }

    long long ans = 0;
    for(auto p : v){
        //cout<<p.first<<" "<<p.second<<endl;
        for(long long i=p.first;i<=p.second;i++){
            if(is_invalid(i)){
                //cout<<i<<endl;
                ans+=i;
            }
        }
    }
    cout<<ans<<endl;
    return 0;
}