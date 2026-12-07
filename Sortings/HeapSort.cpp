#include <vector>
#include <iostream>
#include <cassert>
#include <algorithm>
using namespace std;

void heapify(vector<int>& v, int n, int i) {
    // Find i's children at 2i+1 and 2i+2
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    // Heapify: Always let the bigger num on top. In this case, top is largest.
    if (left < n && v[left] > v[largest]) largest = left; 
    if (right < n && v[right] > v[largest]) largest = right;

    // A child is bigger than the parent: swap them, then recheck below, because the small item that moved down may break the rule again
    if (largest != i) { 
        swap(v[i], v[largest]);
        heapify(v, n, largest);
    }

}

void heapSort(vector<int>& v) {
    int n = v.size();

    // Start at middle
    for (int i= n/2 - 1; i>=0; i--) {
        heapify(v, n, i);
    }

    // Now we have a max-heap. Just need to swap them back
    for (int end = n - 1; end > 0; end--) {
        swap(v[0], v[end]);
        heapify(v, end, 0);
    }
}


void check(vector<int> v) { // Quicker to make test cases
    vector<int> expected = v;
    sort(expected.begin(), expected.end());

    heapSort(v);
    assert(v == expected);
}
int main() {
    check({5, 3, 0, 1, 4, 9, 3, 43});
    check({});
    check({7});
    check({3, 3, 3});
    check({1, 2, 3, 4, 5});
    check({5, 4, 3, 2, 1});

    vector<int> big; // Big vector
    for (int i = 0; i < 5000; i++) big.push_back(i);
    check(big);

    cout << "Passed\n";

    return 0;
}