#include <bits/stdc++.h>
using namespace std;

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

    vector<string> grid;

    string line;
    while(getline(fin, line)) {
        grid.push_back(line);
    }

    int rows = grid.size();
    int cols = grid[0].size();

    vector<vector<int>> direc = {{-1,-1},{-1,0},{-1,1},{0, -1}, {0,1},{1,-1},{1,0},{1,1}};
    long long accesible = 0;
    for(int r=0; r<rows; r++) {
        for(int c=0; c<cols; c++) {
            if(grid[r][c] != '@') continue;
            int neighbours = 0;
            for(auto d : direc) {
                int nr = r + d[0];
                int nc = c + d[1];
                if(nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    if(grid[nr][nc] == '@') neighbours++;
                }
            }
            if(neighbours < 4) accesible++;
        }
    }

    cout<< accesible << "\n";
    return 0;
}
