#include <iostream>
#include<stack>
#include<vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) {
        this -> val = val;
        this -> left = nullptr;
        this -> right = nullptr;
    }
};

vector<int> postorderTraversal(TreeNode* root) {
    vector<int> ans;

    if(root == nullptr) {
        return ans;
    }

    stack<TreeNode*> st1;
    stack<TreeNode*> st2;

    st1.push(root);

    while (!st1.empty()) {
        TreeNode* curr = st1.top();
        st1.pop();

        st2.push(curr);

        if (curr->left != nullptr) {
            st1.push(curr->left);
        }

        if (curr->right != nullptr) {
            st1.push(curr->right);
        }
    }

    while (!st2.empty()) {
        ans.push_back(st2.top()->val);
        st2.pop();
    }

    return ans;
}

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->right->right = new TreeNode(6);

    vector<int> result = postorderTraversal(root);

    cout << "Inorder Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}