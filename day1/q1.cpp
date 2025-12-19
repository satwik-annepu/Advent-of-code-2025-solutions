#include<bits/stdc++.h>
using namespace std;

int main(int argc, char const *argv[]){
    string line;
    int pos = 50;
    int ans = 0;
    ifstream fin(argv[1]);
    while(fin>>line){
        if(line[0]=='L'){
            int data = stoi(line.substr(1));
            pos -= data;
            pos = (pos+100)%100;
            if(pos==0) ans++;
        }
        else if(line[0]=='R'){
            int data = stoi(line.substr(1));
            pos += data;
            pos = (pos+100)%100;
            if(pos==0) ans++;
        }
    }
    cout<<ans<<endl;
    return 0;
}