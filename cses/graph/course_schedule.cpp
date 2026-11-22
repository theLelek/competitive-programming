#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adjacencyList;

vector<int> ans;
vector<int> visited;

bool addCoursesToAns(int currentNode, int firstNode, int depth=1) {
    if (visited.at(currentNode) == firstNode) {
        return false;
    }
    if (visited.at(currentNode) != -1) {
        return true;
    }
    visited.at(currentNode) = firstNode;

    for (int node : adjacencyList.at(currentNode)) {
        bool result = addCoursesToAns(node, firstNode, depth + 1);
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

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adjacencyList.at(b).push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        bool result = addCoursesToAns(i, i);
        if (!result) {
            cout << "IMPOSSIBLE";
            exit(0);
        }
    }

    for (int an : ans) cout << an << " ";
    return 0;
}