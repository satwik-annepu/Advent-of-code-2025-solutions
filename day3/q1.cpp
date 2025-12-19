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

    string str;
    long long ans = 0;

    while (fin >> str) {
        int best = -1;
        int max_right = -1;  // max digit to the right

        for (int i = (int)str.size() - 1; i >= 0; --i) {
            int d = str[i] - '0';
            if (max_right != -1) {
                int cand = d * 10 + max_right;
                if (cand > best) best = cand;
            }
            if (d > max_right) max_right = d;
        }

        ans += best;
    }

    cout << ans << "\n";
    return 0;
}
