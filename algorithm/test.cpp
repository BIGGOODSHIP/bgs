#include"tree_method.h"

void print(std::vector<int>& res){
    for(auto x:res){
        std::cout<<x<<std::endl;
    }
}
 int main(){
    std::vector<int> res;
    std::stack<Node*> st;
    Node node1(1);Node* pnode1=&node1;
    Node node2(2);Node* pnode2=&node2;
    Node node3(3);Node* pnode3=&node3;
    Node node4(4);Node* pnode4=&node4;
    Node node5(5);Node* pnode5=&node5;
    Node node6(6);Node* pnode6=&node6;
    pnode1->left=pnode2;
    pnode1->right=pnode3;
    pnode2->left=pnode4;
    pnode2->right=pnode5;
    pnode3->right=pnode6;
    tree_method::postorder(st,res,pnode1);

    
 }