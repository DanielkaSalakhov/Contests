#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>

int n;
std::vector<std::string> words;
std::map<std::string, int> subseq_to_id;
std::vector<std::string> id_to_subseq;
std::vector<std::vector<int>> adj;
std::vector<int> match;
std::vector<bool> used;

int get_id(const std::string& s) {
    if (subseq_to_id.count(s)) {
        return subseq_to_id[s];
    }
    int id = id_to_subseq.size();
    id_to_subseq.push_back(s);
    subseq_to_id[s] = id;
    return id;
}

// генерация всех подпоследовательностей длины от 1 до 4
void generate(int pos, std::string current, const std::string& word, std::set<int>& s_ids) {
    if (!current.empty()) {
        s_ids.insert(get_id(current));
    }
    if (current.length() == 4) return;
    
    for (int i = pos; i < word.length(); ++i) {
        generate(i + 1, current + word[i], word, s_ids);
    }
}

bool try_kun(int v) {
    if (used[v]) return false;
    used[v] = true;
    for (int to : adj[v]) {
        if (match[to] == -1 || try_kun(match[to])) {
            match[to] = v;
            return true;
        }
    }
    return false;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cin >> n;

    words.resize(n);
    adj.resize(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> words[i];
        std::set<int> s_ids;
        generate(0, "", words[i], s_ids);
        for (int id : s_ids) {
            adj[i].push_back(id);
        }
    }

    int m = id_to_subseq.size();
    match.assign(m, -1);

    int matching_size = 0;
    for (int i = 0; i < n; ++i) {
        used.assign(n, false);
        if (try_kun(i)) {
            matching_size++;
        }
    }

    // удалось найти сокращение для каждого из N слов
    if (matching_size < n) {
        std::cout << -1 << "\n";
    } else {
        std::vector<std::string> ans(n);
        for (int i = 0; i < m; ++i) {
            if (match[i] != -1) {
                ans[match[i]] = id_to_subseq[i];
            }
        }
        for (int i = 0; i < n; ++i) {
            std::cout << ans[i] << "\n";
        }
    }

    return 0;
}