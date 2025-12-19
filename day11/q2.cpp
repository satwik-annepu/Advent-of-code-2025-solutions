#include <bits/stdc++.h>
using namespace std;

unordered_map<string, vector<string>> graph;
long long totalPaths = 0;
long long bothCount = 0;

// Helper to print a path as comma-separated
void printPath(const vector<string> &path) {
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) cout << ",";
        cout << path[i];
    }
    cout << "\n";
}

void dfs(const string &node, unordered_set<string> &visited, vector<string> &path) {
    // push current node on path
    path.push_back(node);

    if (node == "out") {
        // found a full path from start to out
        totalPaths++;

        // check if both "dac" and "fft" are present in path
        bool hasDac = false, hasFft = false;
        for (const auto &pnode : path) {
            if (pnode == "dac") hasDac = true;
            if (pnode == "fft") hasFft = true;
        }

        // print the path
        printPath(path);

        if (hasDac && hasFft) bothCount++;

        // pop and return
        path.pop_back();
        return;
    }

    // avoid cycles (no revisiting nodes on the current path)
    if (visited.count(node)) {
        path.pop_back();
        return;
    }

    visited.insert(node);
    for (const auto &nb : graph[node]) {
        dfs(nb, visited, path);
    }
    visited.erase(node);

    path.pop_back();
}

int main(int argc, char* argv[]) {
    ifstream fin(argv[1]);

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name;
        ss >> name;                // e.g. "aaa:"
        if (!name.empty() && name.back() == ':')
            name.pop_back();       // trim trailing ':'

        string target;
        while (ss >> target) {
            graph[name].push_back(target);
        }
        // ensure nodes with no outgoing edges are represented if needed
        if (graph.find(name) == graph.end()) graph[name] = {};
    }

    // Optional: if the graph lists "out:" line, graph["out"] might be empty - that's fine.

    // Start DFS from "svr"
    vector<string> path;
    unordered_set<string> visited;
    dfs("svr", visited, path);

    cout << "\nTotal paths from svr to out: " << totalPaths << "\n";
    cout << "Paths that visit both dac and fft: " << bothCount << "\n";
    return 0;
}
