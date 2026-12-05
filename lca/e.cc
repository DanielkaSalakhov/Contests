#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

const int MAXN = 1000005;
const int LOG = 21;
int up[MAXN][LOG];
int next_word[MAXN]; 

void build_lifts(int n) {
    for (int v = 0; v <= n; v++) {
        up[v][0] = next_word[v];
    }
    for (int i = 1; i < LOG; i++) {
        for (int v = 0; v <= n; v++) {
            up[v][i] = up[ up[v][i - 1] ][i - 1];
        }
    }
}

int lift(int v, int r) {
    for (int i = 0; i < LOG; i++) {
        if ((r >> i) & 1)
            v = up[v][i];
    }
    return v;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "q", stdout);

    int n, r, c;
    std::cin >> n >> r >> c;

    std::vector<std::string> words(n);
    std::vector<int> lengths(n);
    for (int i = 0; i < n; i++) {
        std::cin >> words[i];
        lengths[i] = (int)words[i].length();
    }

    int right = 0;
    long long current_len = -1;
    for (int left = 0; left < n; left++) {
        while (right < n && current_len + 1 + lengths[right] <= c) {
            current_len += 1 + lengths[right];
            right++;
        }
        next_word[left] = right;
        if (left < right) current_len -= (lengths[left] + 1);
        else { right = left + 1; current_len = -1; }
    }
    next_word[n] = n;

    build_lifts(n);

    int best_start = 0;
    int max_words = -1;
    for (int i = 0; i < n; i++) {
        int end_v = lift(i, r);
        int count = end_v - i;
        if (count > max_words) {
            max_words = count;
            best_start = i;
        }
    }

    if (max_words > 0) {
        int curr = best_start;
        int words_to_print = max_words;
        for (int i = 0; i < r && words_to_print > 0; i++) {
            int start_of_line = curr;
            int end_of_line = std::min(next_word[curr], best_start + max_words);
            
            for (int j = start_of_line; j < end_of_line; j++) {
                std::cout << words[j] << (j == end_of_line - 1 ? "" : " ");
            }
            std::cout << "\n";
            curr = next_word[curr];
            words_to_print -= (end_of_line - start_of_line);
        }
    }

    return 0;
}