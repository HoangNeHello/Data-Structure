#include <iostream>
#include <cassert> // Tell you which line fails

struct ListNode {
    int val;
    ListNode *next;

    // Basic initializer options
    ListNode() : val(0), next(nullptr) {}
    ListNode(int val) : val(val), next(nullptr) {}
    ListNode(ListNode* next, int val) : val(val), next(next) {}
};

class LinkedList {
    private:
        ListNode *head = nullptr;
    public: 
        void add(int val) {
            ListNode* newNode = new ListNode(val);

            // Check if head is NULL
            if (head == nullptr) {
                head = newNode;
                return;
            }

            ListNode *curr = head;
            while (curr->next != nullptr) { // Walk to the last node
                curr = curr->next;
            }
            curr->next = newNode;
        }

        void remove(int target) {
            ListNode *curr = head, *prev = nullptr; // previous is nullptr means it's behind curr when curr = head
            
            while (curr != nullptr) {
                if (curr->val == target) {
                    if (prev == nullptr) { // Head is the target
                        head = curr->next; 
                    }

                    else prev->next = curr->next; // Since prev is behind curr, just re-wire prev to next

                    delete curr; // Because it's a current node
                    return; // Stop 
                }

                // Can't find target, continue
                prev = curr;
                curr = curr->next;
            }
        }

        bool search(int target) {
            ListNode* curr = head;

            while (curr != nullptr) {
                if (curr->val == target) {
                    return true;
                }

                curr = curr->next;
            }

            return false; // Cannot find it
        }

        void print() const { // Check the list
            for (ListNode* curr = head; curr != nullptr; curr=curr->next) {
                std::cout << curr->val << " ";
            
            }
        }

        ~ LinkedList() {
            ListNode *curr = head;
            while (curr != nullptr) {
                ListNode* nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
        }
};

int main() {
     LinkedList list;

    // empty list
    assert(!list.search(5));
    list.remove(5);                 // should not crash

    // build 10 -> 20 -> 30 -> 40
    list.add(10); list.add(20); list.add(30); list.add(40);
    list.print();                   // 10 20 30 40

    // remove head
    list.remove(10);
    assert(!list.search(10));
    list.print();                   // 20 30 40

    // remove middle
    list.remove(30);
    assert(!list.search(30) && list.search(20) && list.search(40));
    list.print();                   // 20 40

    // remove tail
    list.remove(40);
    assert(!list.search(40) && list.search(20));
    list.print();                   // 20

    // remove a value that isn't there
    list.remove(99);
    assert(list.search(20));

    // remove the only node, then reuse the list
    list.remove(20);
    assert(!list.search(20));
    list.add(7);
    assert(list.search(7));
    list.print();                   // 7

    std::cout << "All tests passed\n";
    return 0;
}