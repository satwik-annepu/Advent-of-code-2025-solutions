#include <bits/stdc++.h>
using namespace std;

/*
  Advent of Code 2025 - Day 12 (Part 1)
  Polyomino tiling with backtracking + pruning
*/

struct Item {
    int id;
    int area;
    int placed_r, placed_c;
};

using ShapeVar = tuple<int,int,vector<uint64_t>>; // h, w, rows(bitmask)


// ---------------- Parsing ----------------

void parse_input(
    const vector<string>& lines,
    unordered_map<int, vector<pair<uint64_t,int>>>& shapes,
    vector<tuple<int,int,vector<int>>>& grids
) {
    int current_id = -1;

    for (string line : lines) {
        if (line.empty()) continue;

        if (line.find('x') != string::npos && line.find(':') != string::npos) {
            auto pos = line.find(':');
            string dims = line.substr(0, pos);
            string cnts = line.substr(pos + 1);

            int w, h;
            sscanf(dims.c_str(), "%dx%d", &w, &h);

            stringstream ss(cnts);
            vector<int> counts;
            int x;
            while (ss >> x) counts.push_back(x);

            grids.emplace_back(w, h, counts);
        }
        else if (line.back() == ':') {
            current_id = stoi(line.substr(0, line.size() - 1));
            shapes[current_id] = {};
        }
        else {
            uint64_t val = 0;
            for (char c : line) {
                val = (val << 1) | (c == '#');
            }
            shapes[current_id].push_back({val, (int)line.size()});
        }
    }
}


// ---------------- Shape Variations ----------------

unordered_map<int, vector<ShapeVar>>
generate_variations(const unordered_map<int, vector<pair<uint64_t,int>>>& shapes) {
    unordered_map<int, vector<ShapeVar>> variations;

    for (auto& [sid, rows] : shapes) {
        int max_w = 0;
        for (auto& r : rows) max_w = max(max_w, r.second);

        vector<vector<int>> matrix;
        for (auto& [val, w] : rows) {
            vector<int> row(max_w, 0);
            for (int i = 0; i < w; i++)
                row[max_w - w + i] = (val >> (w - 1 - i)) & 1;
            matrix.push_back(row);
        }

        set<vector<uint64_t>> seen;
        vector<ShapeVar> vars;
        vector<vector<int>> cur = matrix;

        for (int flip = 0; flip < 2; flip++) {
            for (int rot = 0; rot < 4; rot++) {
                int H = cur.size(), W = cur[0].size();
                int minr = H, maxr = -1, minc = W, maxc = -1;

                for (int r = 0; r < H; r++)
                    for (int c = 0; c < W; c++)
                        if (cur[r][c]) {
                            minr = min(minr, r);
                            maxr = max(maxr, r);
                            minc = min(minc, c);
                            maxc = max(maxc, c);
                        }

                if (maxr >= minr) {
                    vector<uint64_t> bits;
                    for (int r = minr; r <= maxr; r++) {
                        uint64_t v = 0;
                        for (int c = minc; c <= maxc; c++)
                            v = (v << 1) | cur[r][c];
                        bits.push_back(v);
                    }

                    if (seen.insert(bits).second) {
                        vars.emplace_back(
                            maxr - minr + 1,
                            maxc - minc + 1,
                            bits
                        );
                    }
                }

                // rotate 90 deg
                vector<vector<int>> nxt(W, vector<int>(H));
                for (int r = 0; r < H; r++)
                    for (int c = 0; c < W; c++)
                        nxt[c][H - 1 - r] = cur[r][c];
                cur.swap(nxt);
            }

            reverse(cur.begin(), cur.end()); // flip
        }

        sort(vars.begin(), vars.end(),
             [](auto& a, auto& b){ return get<0>(a) > get<0>(b); });

        variations[sid] = vars;
    }

    return variations;
}


// ---------------- Pruning ----------------

bool is_space_sufficient(
    const vector<uint64_t>& grid,
    int W, int H,
    int needed_area,
    int min_item_area,
    int slack = 20
) {
    int used = 0;
    for (auto r : grid) used += __builtin_popcountll(r);
    int free_area = W * H - used;

    if (free_area < needed_area) return false;
    if (free_area > needed_area + slack) return true;

    set<pair<int,int>> blocked;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            if ((grid[r] >> (W - 1 - c)) & 1)
                blocked.insert({r, c});
        }
    }

    set<pair<int,int>> vis;
    int usable = 0;

    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            if (blocked.count({r,c}) || vis.count({r,c})) continue;

            queue<pair<int,int>> q;
            q.push({r,c});
            vis.insert({r,c});
            int size = 0;

            while (!q.empty()) {
                auto [x,y] = q.front(); q.pop();
                size++;
                for (auto [dx,dy] : vector<pair<int,int>>{{1,0},{-1,0},{0,1},{0,-1}}) {
                    int nx = x + dx, ny = y + dy;
                    if (0 <= nx && nx < H && 0 <= ny && ny < W &&
                        !blocked.count({nx,ny}) && !vis.count({nx,ny})) {
                        vis.insert({nx,ny});
                        q.push({nx,ny});
                    }
                }
            }

            if (size >= min_item_area)
                usable += size;
            if (usable >= needed_area) return true;
        }
    }

    return usable >= needed_area;
}


// ---------------- Backtracking ----------------

bool solve_recursive(
    vector<uint64_t>& grid,
    vector<Item>& items,
    int idx,
    int W, int H,
    const unordered_map<int, vector<ShapeVar>>& variations,
    int min_global_area
) {
    if (idx == (int)items.size()) return true;

    int rem_area = 0;
    for (int i = idx; i < (int)items.size(); i++)
        rem_area += items[i].area;

    if (!is_space_sufficient(grid, W, H, rem_area, min_global_area))
        return false;

    Item& it = items[idx];
    int sr = 0, sc = 0;
    if (idx > 0 && items[idx - 1].id == it.id) {
        sr = items[idx - 1].placed_r;
        sc = items[idx - 1].placed_c;
    }

    for (auto& [h,w,rows] : variations.at(it.id)) {
        for (int r = sr; r + h <= H; r++) {
            int c0 = (r == sr ? sc : 0);
            for (int c = c0; c + w <= W; c++) {
                bool ok = true;
                int shift = W - c - w;

                for (int i = 0; i < h; i++) {
                    if (grid[r+i] & (rows[i] << shift)) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) continue;

                for (int i = 0; i < h; i++)
                    grid[r+i] |= rows[i] << shift;

                it.placed_r = r;
                it.placed_c = c;

                if (solve_recursive(grid, items, idx+1, W, H, variations, min_global_area))
                    return true;

                for (int i = 0; i < h; i++)
                    grid[r+i] ^= rows[i] << shift;
            }
        }
    }
    return false;
}


// ---------------- Main ----------------

int main(int argc, char const *argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    string s;
    ifstream fin(argv[1]);
    while (getline(fin, s))
        lines.push_back(s);

    unordered_map<int, vector<pair<uint64_t,int>>> shapes;
    vector<tuple<int,int,vector<int>>> queries;

    parse_input(lines, shapes, queries);
    auto variations = generate_variations(shapes);

    unordered_map<int,int> shape_area;
    for (auto& [sid, vars] : variations) {
        int area = 0;
        for (uint64_t row : std::get<2>(vars[0])) {
            area += __builtin_popcountll(row);
        }
        shape_area[sid] = area;
    }


    int answer = 0;

    for (auto& [W, H, counts] : queries) {
        vector<Item> items;

        for (int i = 0; i < (int)counts.size(); i++) {
            for (int k = 0; k < counts[i]; k++)
                items.push_back({i, shape_area[i], 0, 0});
        }

        if (items.empty()) {
            answer++;
            continue;
        }

        sort(items.begin(), items.end(),
             [](auto& a, auto& b){
                 if (a.area != b.area) return a.area > b.area;
                 return a.id < b.id;
             });

        int total_area = 0;
        for (auto& it : items) total_area += it.area;
        if (total_area > W * H) continue;

        vector<uint64_t> grid(H, 0);
        int min_area = items.back().area;

        if (solve_recursive(grid, items, 0, W, H, variations, min_area))
            answer++;
    }

    cout << answer << "\n";
}
