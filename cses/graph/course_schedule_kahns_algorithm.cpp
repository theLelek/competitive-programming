#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector<int> indegreeNodes;
vector<vector<int>> adjacencyList;


int main() {
    int n; int m; cin >> n; cin >> m;
    indegreeNodes.resize(n + 1);
    adjacencyList.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int a; int b;
        cin >> a; cin >> b;
        adjacencyList.at(a).push_back(b);
        indegreeNodes.at(b)++;
    }

    queue<int> q = {};
    for (int i = 1; i < indegreeNodes.size(); i++) {
        if (indegreeNodes.at(i) == 0) {
            q.push(i);
        }
    }

    vector<int> ans = vector<int>();
    while (q.size() != 0) {
        int current = q.front();
        q.pop();
        ans.push_back(current);
        for (int i = 0; i < adjacencyList.at(current).size(); i++) {
            int child = adjacencyList.at(current).at(i);
            indegreeNodes.at(child)--;
            if (indegreeNodes.at(child) == 0) {
                q.push(child);
            }
        }
    }
    if (ans.size() < n) {
        cout << "IMPOSSIBLE";
        exit(0);
    }
    for (auto element : ans) cout << element << " ";
    return 0;
}