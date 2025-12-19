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

    string s;
    long long ans = 0;

    while (fin >> s) {
        int n = s.size();
        int K = 12;
        vector<char> st;
        for (int i = 0; i < n; i++) {
            char d = s[i];

            // while stack isn't empty, current digit is better,
            // and we still have enough digits left to fill K
            while (!st.empty() &&
                   d > st.back() &&
                   (int)st.size() - 1 + (n - i) >= K) {
                st.pop_back();
            }

            // only push if we don't exceed K
            if ((int)st.size() < K)
                st.push_back(d);
        }

        long long num = 0;
        for (char c : st) {
            num = num * 10 + (c - '0');
        }
        ans += num;
    }

    cout << ans << "\n";
    return 0;
}
