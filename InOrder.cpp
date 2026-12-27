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

vector<int> inorderTraversal(TreeNode* root) {
    vector<int> ans;
    stack<TreeNode*> st;

    TreeNode* curr = root;

    while(curr != nullptr || !st.empty()) {
        while(curr != nullptr) {
            st.push(curr);
            curr = curr -> left;
        }

        curr = st.top();
        st.pop();
        ans.push_back(curr -> val);

        curr = curr -> right;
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

    vector<int> result = inorderTraversal(root);

    cout << "Inorder Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}