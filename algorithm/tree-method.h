#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>
struct Node{
    int val;
    struct Node* left;
    struct Node* right;
};

//非递归方法前序遍历二叉树
void preorder(std::stack<Node*>& st,std::vector<int>& res,Node* root){
    if(!root){
        return;
    }
    st.push(root);
    while(!st.empty()){
        Node* node=st.top();
        res.push_back(node->val);
        st.pop();
        if(node->right){st.push(node->right);}
        if(node->left){st.push(node->left);}
    }
}

//非递归方法后序遍历二叉树
void postorder(std::stack<Node*>& st,std::vector<int>& res,Node* root){
    if(!root){
        return;
    }
    st.push(root);
    while(!st.empty()){
        Node* node=st.top();
        res.push_back(node->val);
        st.pop();
        if(node->left){st.push(node->left);}
        if(node->right){st.push(node->right);}
    }
    std::reverse(res.begin(),res.end());
}


//非递归方法中序遍历二叉树
void midorder(std::stack<Node*>& st,std::vector<int>& res,Node* root){
    if(!root){
        return;
    }
    Node* current=root;
    while(!st.empty()||current!=nullptr){
        while(current!=nullptr){
            st.push(current);
            current=current->left;
        }
        current=st.top();
        res.push_back(current->val);
        st.pop();
        current=current->right;
    }
}