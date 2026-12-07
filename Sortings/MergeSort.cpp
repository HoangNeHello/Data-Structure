#include <vector>
#include <iostream>
#include <cassert>
#include <algorithm>
using namespace std;

vector<int> merge(const vector<int>& a, const vector<int>& b) {
    vector<int> output;
    int i=0, j=0; // i to track a, j to track b

    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) output.push_back(a[i++]);
        else output.push_back(b[j++]);
    }

    // Left-over
    while (i<a.size()) output.push_back(a[i++]);
    while (j<b.size()) output.push_back(b[j++]);

    return output;
}

vector<int> mergeSort(const vector<int>& v) {
    // Base case to stop
    if (v.size() == 1 || v.size() == 0) return v;
    size_t mid = v.size() / 2;

    vector<int> left(v.begin(), v.begin() + mid); 
    vector<int> right(v.begin() + mid, v.end());

    // Sort left
    left = mergeSort(left);
    // Sort right
    right = mergeSort(right);
    // Return the merge of two
    return merge(left, right);
}


void check(vector<int> v) { // Quicker to make test cases
    vector<int> expected = v;
    sort(expected.begin(), expected.end());
    assert(mergeSort(v) == expected);
}
int main() {
    check({5, 3, 0, 1, 4, 9, 3, 43});
    check({});
    check({7});
    check({3, 3, 3});
    check({1, 2, 3, 4, 5});
    check({5, 4, 3, 2, 1});
    cout << "Passed\n"; // Assert will tell if it fails or not
    return 0;
}