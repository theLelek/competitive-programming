#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adjacencyList;
vector<int> amountOfChildren; // distance to root


int initializeDepth(int node, int currentDepth) {
    int amount = 0;
    for (auto child : adjacencyList.at(node)) {
        amount += 1 + initializeDepth(child, currentDepth + 1);
    }
    amountOfChildren.at(node) = amount;
    return amount;
}


int main() {
    int n; cin >> n;
    adjacencyList.resize(n + 1);
    amountOfChildren.resize(n + 1);

    for (int i = 2; i <= n; i++) {
        int c; cin >> c;
        adjacencyList.at(c).push_back(i);
    }

    initializeDepth(1, 0);

    for (int i = 1; i < amountOfChildren.size(); i++) {
        cout << amountOfChildren.at(i) << " ";
    }
    return 0;
}