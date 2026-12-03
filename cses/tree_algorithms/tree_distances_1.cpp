#include <iostream>
#include <limits.h>
#include <vector>

using namespace std;

vector<vector<int>> adjacencyList;
vector<int> maxDistanceDp;

int getMaxDistance(int node, int parent) {
//    if (maxDistanceDp.at(node) != -1) {
//        return maxDistanceDp.at(node);
//    }
    int best = 0;
    for (int child : adjacencyList.at(node)) {
        if (child == parent) continue;
        best = max(best, 1 + getMaxDistance(child, node));
    }
    maxDistanceDp.at(node) = best;
    return best;
}


int main() {
    int n; cin >> n;
    adjacencyList.resize(n + 1);
    maxDistanceDp.resize(n + 1, -1);

    for (int i = 0; i < n - 1; i++) {
        int a; int b;
        cin >> a; cin >> b;
        adjacencyList.at(a).push_back(b);
        adjacencyList.at(b).push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        cout << getMaxDistance(i, -1) << " ";
    }
    return 0;
}