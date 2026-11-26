#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adjacencyList;

vector<int> ans;
vector<bool> visited;
vector<bool> currentVisited;

bool addCoursesToAns(int currentNode, int depth=1) {
    if (currentVisited.at(currentNode)) {
        return false;
    }
    if (visited.at(currentNode)) {
        return true;
    }
    visited.at(currentNode) = true;
    currentVisited.at(currentNode) = true;

    for (int node : adjacencyList.at(currentNode)) {
        bool result = addCoursesToAns(node, depth + 1);
        if (!result) return false;
    }
    ans.push_back(currentNode);
    return true;
}

int main() {
    int n; int m;
    cin >> n; cin >> m;

    adjacencyList.resize(n + 1);
    visited.resize(n + 1, -1);
    currentVisited.resize(n + 1, -1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adjacencyList.at(b).push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        bool result = addCoursesToAns(i, i);
        fill(currentVisited.begin(), currentVisited.end(), false);
        if (!result) {
            cout << "IMPOSSIBLE";
            exit(0);
        }
    }

    for (int an : ans) cout << an << " ";
    return 0;
}