#include <iostream>
#include <limits.h>
#include <vector>

using namespace std;

vector<long long> inputNumbers;
vector<long long> segTreeSum;

long long buildSegTree(long long left, long long right, long long index) {
    if (left == right) {
        segTreeSum.at(index) = inputNumbers.at(left);
        return segTreeSum.at(index);
    }
    long long m = left + (right - left) / 2;
    long long sum = 0;
    sum += buildSegTree(left, m, index * 2);
    sum += buildSegTree(m + 1, right, index * 2 + 1);
    segTreeSum.at(index) = sum;
    return sum;

}

long long answer(long long leftQuery, long long rightQuery, long long index, long long leftSeg, long long rightSeg) {
    // completely outside
    if (leftQuery > rightSeg || rightQuery < leftSeg) {
        return 0;
    }
    // completely inside
    if (leftQuery <= leftSeg && rightQuery >= rightSeg) {
        return segTreeSum.at(index);
    }

    long long ans = 0;
    long long m = (leftSeg + rightSeg) / 2;
    ans += answer(leftQuery, rightQuery, index * 2, leftSeg, m);
    ans += answer(leftQuery, rightQuery, index * 2 + 1, m + 1, rightSeg);
    return ans;
}

long long update(long long fromSeg, long long toSeg, long long segIndex, long long targetIndex, long long targetValue) {
    if (!(targetIndex >= fromSeg && targetIndex <= toSeg)) {
        return segTreeSum.at(segIndex);
    }
    if (fromSeg == toSeg && fromSeg == targetIndex) {
        segTreeSum.at(segIndex) = targetValue;
        return targetValue;
    }

    long long m = (fromSeg + toSeg) / 2;
    long long leftChild = update(fromSeg, m, segIndex * 2, targetIndex, targetValue);
    long long rightChild = update(m + 1, toSeg, segIndex * 2 + 1, targetIndex, targetValue);

    long long sum = leftChild + rightChild;
    segTreeSum.at(segIndex) = sum;
    return sum;
}


int main() {
    long long n; long long q;
    cin >> n; cin >> q;
    segTreeSum.resize(n * 4 + 5, INT_MIN / 2);

    for (long long i = 0; i < n; i++) {
        long long c; cin >> c;
        inputNumbers.push_back(c);
    }

    buildSegTree(0, inputNumbers.size() - 1, 1);

    for (long long i = 0; i < q; i++) {
        long long a; long long b; long long c;
        cin >> a; cin >> b; cin >> c;
        if (a == 1) {
            // update
            update(0, inputNumbers.size() - 1, 1, b - 1, c);
        } else {
            // answer
            cout << answer(b - 1, c - 1, 1, 0, inputNumbers.size() - 1) << "\n";
        }
    }
    return 0;
}