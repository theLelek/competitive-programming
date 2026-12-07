#include <iostream>
#include <limits.h>
#include <vector>

using namespace std;

vector<int> inputNumbers;
vector<int> segTreeSum;

int buildSegTree(int left, int right, int index) {
    if (left == right) {
        segTreeSum.at(index) = inputNumbers.at(left);
        return segTreeSum.at(index);
    }
    int m = left + (right - left) / 2;
    int sum = 0;
    sum += buildSegTree(left, m, index * 2);
    sum += buildSegTree(m + 1, right, index * 2 + 1);
    segTreeSum.at(index) = sum;
    return sum;

}

int answer(int leftQuery, int rightQuery, int index, int leftSeg, int rightSeg) {
    // completely outside
    if (leftQuery > rightSeg || rightQuery < leftSeg) {
        return 0;
    }
    // completely inside
    if (leftQuery <= leftSeg && rightQuery >= rightSeg) {
        return segTreeSum.at(index);
    }

    int ans = 0;
    int m = (leftSeg + rightSeg) / 2;
    ans += answer(leftQuery, rightQuery, index * 2, leftSeg, m);
    ans += answer(leftQuery, rightQuery, index * 2 + 1, m + 1, rightSeg);
    return ans;
}

void update(int from, int to115) {

}


int main() {
    int n; int q;
    cin >> n; cin >> q;
    segTreeSum.resize(n * 4 + 5, INT_MIN / 2);

    for (int i = 0; i < n; i++) {
        int c; cin >> c;
        inputNumbers.push_back(c);
    }

    buildSegTree(0, inputNumbers.size() - 1, 1);

    cout << answer(1, 4, 1, 0, inputNumbers.size() - 1);

    return 0;
}