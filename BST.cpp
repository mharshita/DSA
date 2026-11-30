#include <iostream>
#include <vector>
#include <utility>
#include <map>
using namespace std;

struct TreeNode {
    int key;
    int frequency;

    TreeNode* left;
    TreeNode* right;

    TreeNode(int k, int frequency) {
        key = k;
        frequency = frequency;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
    private:
        TreeNode* root;

        TreeNode* insert(TreeNode* root, int key, int frequency) {
            if(root == nullptr) {
                return new TreeNode(key, frequency);
            }

            if(key < root -> key) {
                root -> left = insert(root -> left, key, frequency);
            } else if(key > root -> key) {
                root -> right = insert(root -> right, key, frequency);
            } else {
                root -> frequency += frequency;
            }

            return root;
        }

        void inorder(TreeNode* root) {
            if(root == nullptr) {
                return;
            }

            inorder(root -> left);

            cout<<root -> key<<"(frequency: "<<root -> frequency<<")"<<endl;

            inorder(root -> right);
        }

        void deleteTree(TreeNode* root) {
            if(root == nullptr) {
                return;
            }

            deleteTree(root -> left);
            deleteTree(root -> right);

            delete(root);
        }

    public:
        BST() {
            root = nullptr;
        }

        void buildBST(map<int, int>& freq) {

            for(auto& itr: freq) {
                root = insert(root, itr.first, itr.second);
            }
        }

        void display() {
            inorder(root);
        }

        ~BST() {
            deleteTree(root);
        }
};

int main() {

    int arr[] = {5, 3, 7, 3, 8, 5, 5, 2};

    int n = sizeof(arr) / sizeof(arr[0]);

    map<int, int> freq;

    for (int i = 0; i < n; i++) {
        freq[arr[i]]++;
    }

    BST bst;

    bst.buildBST(freq);

    cout << "BST Inorder Traversal:" << endl;

    bst.display();

    return 0;
}
