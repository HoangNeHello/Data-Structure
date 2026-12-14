#include <iostream>
#include <bitset>
using namespace std;

int getBit(int num, int pos) {
    return (num >> pos) & 1;
}

int setBit(int num, int pos) {
    return num | (1 << pos);
}

int clearBit(int num, int pos) {
    return num & ~(1 << pos);
}

int main() {
    int num = 10; // Binary: 1010 (Positions: 3, 2, 1, 0)
    cout << "Original:  " << num << " (" << bitset<4>(num) << ")\n\n";

    // 1. GET bit at pos 3
    int bit = getBit(num, 3);
    cout << "Get pos 3: " << bit << "\n\n";

    // 2. SET bit at pos 0 (turns 1010 into 1011)
    int afterSet = setBit(num, 0);
    cout << "Set pos 0: " << afterSet << " (" << bitset<4>(afterSet) << ")\n\n";

    // 3. CLEAR bit at pos 1 (turns 1010 into 1000)
    int afterClear = clearBit(num, 1);
    cout << "Clear pos 1: " << afterClear << " (" << bitset<4>(afterClear) << ")\n";

    return 0;
}
