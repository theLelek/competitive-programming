#include <iostream>
#include <vector>

using namespace std;

vector<long long> segTreeSum;
vector<long long> lazy; // pending updates on children

void update(long long segFrom, long long segTo, long long segIndex, long long toAdd, long long queryFrom, long long queryTo) {
    // outside
    if (segFrom > queryTo || segTo < queryFrom) {
        return;
    }
    // inside
    if (segFrom >= queryFrom && segTo <= queryTo) {
        long long amountChildren = segTo - segFrom + 1;
        segTreeSum.at(segIndex) += toAdd * amountChildren;
        lazy.at(segIndex) += toAdd; // sets pending lazy value
        return;
    }

    long long m = (segFrom + segTo) / 2;
    long long leftLength = m - segFrom + 1;
    long long rightLength = segTo - (m + 1) + 1;

    segTreeSum.at(segIndex * 2) += leftLength * lazy.at(segIndex);
    segTreeSum.at(segIndex * 2 + 1) += rightLength * lazy.at(segIndex);

    lazy.at(segIndex * 2) += lazy.at(segIndex);
    lazy.at(segIndex * 2 + 1) += lazy.at(segIndex);
    lazy.at(segIndex) = 0;

    update(segFrom, m, segIndex * 2, toAdd, queryFrom, queryTo);
    update(m + 1, segTo, segIndex * 2 + 1, toAdd, queryFrom, queryTo);

    segTreeSum.at(segIndex) = segTreeSum.at(segIndex * 2) + segTreeSum.at(segIndex * 2 + 1);
}

long long answer(long long segFrom, long long segTo, long long segIndex, long long queryFrom, long long queryTo) {
    // outside
    if (segFrom > queryTo || segTo < queryFrom) {
        return 0;
    }
    // completely inside
    if (segFrom >= queryFrom && segTo <= queryTo) {
        return segTreeSum.at(segIndex);
    }

    lazy.at(segIndex * 2) += lazy.at(segIndex);
    lazy.at(segIndex * 2 + 1) += lazy.at(segIndex);

    long long m = (segFrom + segTo) / 2;
    long long lengthLeft = m - segFrom + 1;
    long long lengthRight = segTo - (m + 1) + 1;

    segTreeSum.at(segIndex * 2) += lazy.at(segIndex) * lengthLeft;
    segTreeSum.at(segIndex * 2 + 1) += lazy.at(segIndex) * lengthRight;
    lazy.at(segIndex) = 0;

    long long l = answer(segFrom, m, segIndex * 2, queryFrom, queryTo);
    long long r = answer(m + 1, segTo, segIndex * 2 + 1, queryFrom, queryTo);

    long long ans = l + r;
    return ans;
}

void handleTestCase() {
    long long n; long long c;
    cin >> n; cin >> c;

    segTreeSum.resize(n * 4 + 5);
    lazy.resize(n * 4 + 5);

    for (long long i = 0; i < c; i++) {
        long long a; long long p; long long q;
        cin >> a; cin >> p; cin >> q;
        if (a == 0) {
            // update
            long long v;
            cin >> v;
            update(0, n - 1, 1, v, p - 1, q - 1);
        } else {
            // answer
            cout << answer(0, n - 1, 1, p - 1, q - 1) << "\n";
        }
    }
}

int main() {
    long long t;
    cin >> t;

    for (long long i = 0; i < t; i++) {
        handleTestCase();
        segTreeSum = vector<long long>();
        lazy = vector<long long>();
    }

    long long n = 4;
    segTreeSum.resize(n * 4 + 5);
    lazy.resize(n * 4 + 5);

    //update(0, n - 1, 1, 5, 0, n - 1);
    //update(0, n - 1, 1, 5, 0, 0);
    //update(0, n - 1, 1, 5, 0);
    //cout << answer(0, n - 1, 1, 0, 1);


    return 0;
}
