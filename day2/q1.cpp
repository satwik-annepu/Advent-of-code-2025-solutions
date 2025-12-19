#include<bits/stdc++.h>
using namespace std;

bool is_invalid(long long x){
    string s = to_string(x);
    int n = s.size();
    if(n%2!=0) return false;
    for(int i=0;i<n/2;i++){
        if(s[i]!=s[(n/2)+i]) return false;
    }
    return true;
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