#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

int getIndexOfFirstTrue(vector<bool> &bools) {
    for (int i = 1; i < bools.size(); i++) {
        if (bools.at(i)) return i;
    }
    return -1;
}

vector<vector<int>> adjacencyList;
vector<int> amountOfIncomingEdges;

int main() {
    int n; int m;
    cin >> n; cin >> m;
    adjacencyList.resize(n + 1);
    amountOfIncomingEdges.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int a; int b;
        cin >> a; cin >> b;
        adjacencyList.at(a).push_back(b);
        amountOfIncomingEdges.at(b)++;
    }

    queue<int> q = queue<int>();
    for (int i = 1; i < amountOfIncomingEdges.size(); i++) {
        if (amountOfIncomingEdges.at(i) == 0) {
            q.push(i);
        }
    }

    vector<int> nodesNotInCycle = vector<int>();
    vector<bool> isNodeInCycle = vector<bool>(n + 1, true);
    while (!q.empty()) {
        int currentNode = q.front();
        q.pop();

        nodesNotInCycle.push_back(currentNode);
        isNodeInCycle.at(currentNode) = false;

        for (auto child : adjacencyList.at(currentNode)) {
            amountOfIncomingEdges.at(child)--;
            if (amountOfIncomingEdges.at(child) == 0) {
                q.push(child);
            }
        }
    }

    if (nodesNotInCycle.size() == n) { // graph contains no cycles
        cout << "IMPOSSIBLE";
        exit(0);
    }

    deque<int> ans = deque<int>();
    int firstNode = getIndexOfFirstTrue(isNodeInCycle);
    ans.push_back(firstNode);
    bool isInFirstIteration = true;
    while (true) {
        int currentNode = ans.back();
        if (currentNode == firstNode && !isInFirstIteration) break;

        for (int child : adjacencyList.at(currentNode)) {
            if (isNodeInCycle.at(child)) {
                ans.push_back(child);
                break;
            }
        }
        isInFirstIteration = false;
    }

    cout << ans.size() << "\n";
    for (int element : ans) {
        cout << element << " ";
    }
    return 0;
}