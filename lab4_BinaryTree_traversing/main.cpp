#include <iostream>
#include <queue>
using namespace std;

class Node
{
    

public:
    int data;
    Node* left;
    Node* right;
    Node(int data){
        this->data = data;
        left = right = nullptr;
    }

};

class BinaryTree
{
private:
    Node* root;

    int maxDepthRecursive(Node* node)
    {
        if (node == nullptr) return 0;
        int LeftDepth = maxDepthRecursive(node->left);
        int RightDepth = maxDepthRecursive(node->right);
        return 1+(LeftDepth > RightDepth ? LeftDepth :RightDepth);
    }

public:
    BinaryTree() { root = nullptr; }

    void insert(int data)
    {
        Node* node = new Node(data);
        if(root == nullptr) { root = node; return;}
        queue <Node*> q;
        q.push(root);

        while(!q.empty()){
            Node* cur = q.front();
            q.pop();
            if(cur->left == nullptr){cur->left = node ; return;}
            if(cur->right == nullptr){cur->right = node ; return;}
            q.push(cur->left);
            q.push(cur->right);

        }
        
    }

    int maxDepthRecursive() { return maxDepthRecursive(root); }

    int maxDepthIterative()
    {
        if (root == nullptr)return 0;
        queue <Node*> q;
        q.push(root);
        int depth = 0;
        while(!q.empty()){
            int levelsize = q.size();
            for ( int i = 0 ; i < levelsize ; i++){

                Node*cur = q.front();
                q.pop();
                if(cur->left)q.push(cur->left);
                if(cur->right) q.push(cur->right);
                
            }
            depth++;
        }
        return depth;

       
    }
};

int main()
{
    BinaryTree tree;
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl;   // 0 0

    for (int v = 1; v <= 7; v++)
        tree.insert(v);
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl;   // 3 3

    tree.insert(8);
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl;   // 4 4
    return 0;
}