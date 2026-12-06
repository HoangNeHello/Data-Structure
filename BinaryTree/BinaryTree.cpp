#include <iostream>
#include <cassert>
#include <queue>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    // Initialization options
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
    TreeNode(int val, TreeNode* left, TreeNode* right) : val(val), left(left), right(right) {}
};

class BinaryTree {
    private:
        TreeNode* root = nullptr;

        TreeNode* removeNode(TreeNode* root, int target) { // Recursively traverse the branch and relink the subtree on the way up
            // Tree is already empty
            if (root == nullptr) return nullptr;

            if (target < root->val) root->left = removeNode(root->left, target);
            else if (target > root->val) root->right = removeNode(root->right, target);

            else { // Found the target
                // In case one child only
                if (root->left == nullptr) {TreeNode* r = root->right; delete root; return r;}
                if (root->right == nullptr) {TreeNode* l = root->left; delete root; return l;}

                // Two children case: Take the right child's smallest value
                TreeNode* successor = root->right;
                while (successor->left) { // Go to the leftmost node
                    successor = successor->left;
                }
                root->val = successor->val; // Steal its value

                root->right = removeNode(root->right, successor->val); // Go to that smallest child of the right side and delete it
            }
            
            return root;
        }

        // void destroy(TreeNode* node) { // For destructor, to traverse among the children
        //     if (node == nullptr) return;

        //     destroy(node->left);
        //     destroy(node->right);

        //     delete node;
        // }

        void inorder(TreeNode* node) { // For printing, if we print with BFS, different trees will have the same output.
            if (node == nullptr) return;
            
            inorder(node->left);
            std::cout << node->val << " "; 
            inorder(node->right);
        }

    public:
        void add(int val) {
            TreeNode* newNode = new TreeNode(val);

            // If the tree is empty, let the root be the new one, and done.
            if (root == nullptr) {
                root = newNode;
                return;
            }

            TreeNode* curr = root;
            while (true) {
                // If val < node.val, go left. Otherwise, go right.
                if (val < curr->val) {
                    if (curr->left == nullptr) {
                        curr->left = newNode;
                        return;
                    }
                    curr = curr->left; //Continue traversing (Same for right)
                } 
                else {
                    if (curr->right == nullptr) {
                        curr->right = newNode;
                        return;
                    }
                    curr = curr->right;
                }
            }
        }

        void remove(int target) {
            root = removeNode(root, target);
        }

        void search(int target) {
            TreeNode* curr = root;

            while (curr != nullptr) {
                if (target < curr->val) {
                    curr = curr->left;
                } 
                else if (target > curr->val) {
                    curr = curr->right;
                } 
                else {
                    std::cout << "Found: " << curr->val << "\n";
                    return;
                }
            }

            std::cout << "Cannot find" << "\n";
        }

        void print() {
            inorder(root);
            std::cout << "\n";
        }

    
    ~BinaryTree() { // Using BFS to delete
        if (root == nullptr) return;

        std::queue<TreeNode*> q; q.push(root);
        while (!q.empty()) {
            int level = q.size();

            for (int i=0; i<level; i++) {
                TreeNode* node = q.front();
                

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);

                delete node; // Delete the current node
                q.pop();
            }
        }
        return;
    }
};

int main() {
    BinaryTree tree;

    tree.add(5);
    tree.add(10);
    tree.add(2);
    tree.add(7);
    tree.add(1);

    tree.search(5);
    tree.search(12);

    tree.print();

    tree.remove(5);
    tree.print();
    tree.search(5);

    return 0;
}