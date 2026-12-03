
class DisjointSet {
public:
    vector<int> parent;
    vector<int> rankValue;

    DisjointSet(int n) {
        parent.resize(n + 1);
        rankValue.assign(n + 1, 0);

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findParent(int node) {
        if (parent[node] == node) return node;

        return parent[node] = findParent(parent[node]);
    }

    void unionByRank(int u, int v) {
        int rootU = findParent(u);
        int rootV = findParent(v);

        if (rootU == rootV) return;

        if (rankValue[rootU] < rankValue[rootV]) {
            swap(rootU, rootV);
        }

        parent[rootV] = rootU;

        if (rankValue[rootU] == rankValue[rootV]) {
            rankValue[rootU]++;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        DisjointSet dsu(s.size());

        for (auto& p : pairs) {
            dsu.unionByRank(p[0], p[1]);
        }

        map<int, vector<int>> mp;

        for (int i = 0; i < s.size(); i++) {
            int root = dsu.findParent(i);
            mp[root].push_back(i);
        }

        for (auto& [key, indices] : mp) {

            vector<char> chars;

            for (int idx : indices) {
                chars.push_back(s[idx]);
            }

            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
