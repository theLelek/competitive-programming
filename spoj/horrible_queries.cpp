#include <iostream>
#include <vector>

using namespace std;

vector<int> segTreeSum;
vector<int> lazy; // pending updates on children

void update(int segFrom, int segTo, int segIndex, int toAdd, int queryFrom, int queryTo) {
    // outside
    if (segFrom > queryTo || segTo < queryFrom) {
        return;
    }
    // inside
    if (segFrom >= queryFrom && segTo <= queryTo) {
        int amountChildren = segTo - segFrom + 1;
        segTreeSum.at(segIndex) += toAdd * amountChildren;
        lazy.at(segIndex) += toAdd; // sets pending lazy value
        return;
    }

    int m = (segFrom + segTo) / 2;
    int leftLength = m - segFrom + 1;
    int rightLength = segTo - (m + 1) + 1;

    segTreeSum.at(segIndex * 2) += leftLength * lazy.at(segIndex);
    segTreeSum.at(segIndex * 2 + 1) += rightLength * lazy.at(segIndex);

    lazy.at(segIndex * 2) += lazy.at(segIndex);
    lazy.at(segIndex * 2 + 1) += lazy.at(segIndex);
    lazy.at(segIndex) = 0;

    update(segFrom, m, segIndex * 2, toAdd, queryFrom, queryTo);
    update(m + 1, segTo, segIndex * 2 + 1, toAdd, queryFrom, queryTo);

    segTreeSum.at(segIndex) = segTreeSum.at(segIndex * 2) + segTreeSum.at(segIndex * 2 + 1);
}

int answer(int segFrom, int segTo, int segIndex, int queryFrom, int queryTo) {
    // outside
    if (segFrom > queryTo || segTo < queryFrom) {
        return 0;
    }
    // completely inside
    if (segFrom >= queryFrom && segTo <= queryTo) {
        return segTreeSum.at(segIndex);
    }

    int m = (segFrom + segTo) / 2;
    int l = answer(segFrom, m, segIndex * 2, queryFrom, queryTo);
    int r = answer(m + 1, segTo, segIndex * 2 + 1, queryFrom, queryTo);

    int ans = l + r;
    segTreeSum.at(segFrom) = ans;
    return ans;
}

void handleTestCase() {
    int n; int c;
    cin >> n; cin >> c;

    segTreeSum.resize(n * 4 + 5);
    lazy.resize(n * 4 + 5);

//    update(0, n - 1, 1, )


}

int main() {
    int t;
//    cin >> t;

//    for (int i = 0; i < t; i++) {
//        handleTestCase();
//    }

    int n = 4;
    segTreeSum.resize(n * 4 + 5);
    lazy.resize(n * 4 + 5);

//    update(0, n - 1, 1, 5, 0, n - 1);
//    update(0, n - 1, 1, 5, 0, 0);
    update(0, n - 1, 1, 5, 0, 1);
    update(0, n - 1, 1, 5, 0, 0);
//    update(0, n - 1, 1, 5, 0);
//    cout << answer(0, n - 1, 1, 0, 1);


    return 0;
}
