#include <iostream>
#include <vector>

using namespace std;

vector<int> segTreeSum;
vector<int> lazy; // pending updates on children

int update(int segFrom, int segTo, int segIndex, int toAdd, int queryFrom, int queryTo) {
    // outside
    if (queryFrom > segTo || queryTo < segFrom) {
        return 0;
    }
    // inside
    if (segFrom >= queryFrom && segTo <= queryTo) {
        segTreeSum.at(segIndex) += toAdd;
        lazy.at(segIndex) = toAdd;
        return segTreeSum.at(segIndex);
    }

    int m = (segFrom + segTo) / 2;
    int currentLazy = lazy.at(segIndex);
    int left = update(segFrom, m, segIndex * 2, toAdd + currentLazy, queryFrom, queryTo);
    int right = update(m + 1, segTo, segIndex * 2 + 1, toAdd + currentLazy, queryFrom, queryTo);

    int result = left + right;
    segTreeSum.at(segIndex) = result;
    return result;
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

    int n = 5;
    segTreeSum.resize(n * 4 + 5);
    lazy.resize(n * 4 + 5);

    update(0, n - 1, 1, 5, 0, n - 1);

    return 0;
}
