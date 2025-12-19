#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

unordered_map<string, vector<string>> graph;
ll totalPaths = 0;

void dfs(const string &node, unordered_set<string> &visited) {
    if (node == "out") {
        totalPaths++;
        return;
    }
    if (visited.count(node)) return;

    visited.insert(node);
    for (auto &next : graph[node]) {
        dfs(next, visited);
    }
    visited.erase(node);
}

int main(int argc, char* argv[]) {

    ifstream fin(argv[1]);

    string line;
    while(getline(fin,line)){
        if(line.empty()) continue;

        stringstream ss(line);
        string name;
        ss>>name;

        if(!name.empty()&&name.back()==':') name.pop_back();

        string target;
        while(ss>>target) graph[name].push_back(target);
    }

    unordered_set<string> visited;
    dfs("svr",visited);

    cout<<totalPaths<<endl;
    return 0;
}
