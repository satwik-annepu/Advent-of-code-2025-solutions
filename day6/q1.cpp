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

    vector<vector<ll>> numbers;
    vector<char> operation;

    string line;
    while(getline(fin, line)) {

        if(isdigit(line[0])){
            vector<ll> nums;
            string a;
            for(ll i=0;i<line.size();i++){
                if(isdigit(line[i])){
                    a+=line[i];
                }else{
                    if(!a.empty()){
                        nums.push_back(stoll(a));
                        a="";
                    }
                }
            }
            if(!a.empty()){
                nums.push_back(stoll(a));
            }
            numbers.push_back(nums);
        }else{
            for(ll i=0;i<line.size();i++){
                if(line[i]=='+' || line[i]=='*'){
                    operation.push_back(line[i]);
                }
            }  
        }
    }

    ll result = 0;
    ll n = numbers[0].size();
    ll m = numbers.size();
    for(int i = 0;i<n;i++){
        ll res = numbers[0][i];
        for(int j=1;j<m;j++){
            if(operation[i]=='+'){
                res += numbers[j][i];
            }else if(operation[i]=='*'){
                res *= numbers[j][i];
            }
        }
        result += res;
    }

    cout<<result<<endl;
    return 0;
}
