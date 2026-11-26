#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adjacencyList;

vector<int> ans;
vector<int> visited; // 0 = unvisited, 1 = being traversed, 2 = visited

bool addCoursesToAns(int currentNode) {
    if (visited.at(currentNode) == 2) {
        return true;
    }
    if (visited.at(currentNode) == 1) {
        return false;
    }
    visited.at(currentNode) = 1;

    for (int node : adjacencyList.at(currentNode)) {
        bool result = addCoursesToAns(node);
        if (!result) return false;
    }
    visited.at(currentNode) = 2;
    ans.push_back(currentNode);
    return true;
}

int main() {
    int n; int m;
    cin >> n; cin >> m;

    adjacencyList.resize(n + 1);
    visited.resize(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adjacencyList.at(b).push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        bool result = addCoursesToAns(i);
        if (!result) {
            cout << "IMPOSSIBLE";
            exit(0);
        }
    }

    for (int an : ans) cout << an << " ";
    return 0;
}