#include <vector>
#include <iostream>
#include <cassert>
#include <algorithm>
using namespace std;

int partition(vector<int>& v, int low, int high) {
    int pivot = v[high]; // Because we swap in quickSort()
    int i = low; // i is the edge of the small region, and the swap teleports small numbers to it. Small region is where small nums < pivot goes

    for (int j=low; j<high; j++) {
        // Any number < pivot goes left
        if (v[j] < pivot) {
            swap(v[i], v[j]);
            i++;
        }
    }

    // Otherwise, goes right
    swap(v[i], v[high]); // Because i sits at the between of a < pivot (here) < b
    return i;
}

// Sort in place, so we don't use const here
void quickSort(vector<int>& v, int low, int high) {
    if (low >= high) return;

    int pivot = low + rand() % (high - low +1); // Let the pivot be the random position to avoid worst case

    swap(v[pivot], v[high]); // Swap to high because we pick randomly, so we put at the end to find it easier

    // Call partition and keep the returned index
    int p = partition(v, low , high);

    // Recurse left side
    quickSort(v, low, p-1);
    // Recurse right side
    quickSort(v, p+1, high);
}


void check(vector<int> v) { // Quicker to make test cases
    vector<int> expected = v;
    sort(expected.begin(), expected.end());

    quickSort(v, 0, (int)v.size()-1);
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