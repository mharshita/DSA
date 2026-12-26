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

vector<int> preorderTraversal(TreeNode* root) {
    vector<int> ans;

    if(root == nullptr) {
        return ans;
    }

    stack<TreeNode*> st;
    st.push(root);

    while(!st.empty()) {
        TreeNode* node = st.top();
        st.pop();

        if(node -> right != nullptr) {
            st.push(node -> right);
        }

        if(node -> left != nullptr) {
            st.push(node -> left);
        }

        ans.push_back(node -> val);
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

    vector<int> result = preorderTraversal(root);

    cout << "Preorder Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}