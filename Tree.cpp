#include <iostream>
using namespace std;

class AVL{
    private:
        struct Node{
            int value;
            Node* left;
            Node* right;
            Node (int value): value(value), left(nullptr), right(nullptr) {}
        };
        Node* root;
    public:
        AVL(): root(nullptr) {}
        int TreeHeight(Node* root){ 
            if ( root == nullptr ) return 0;
            return 1 + max(TreeHeight(root->left),TreeHeight(root->right));
        }

        bool isBalanced(Node* root){ 
            if ( root == nullptr ) return true;
            int delta = TreeHeight(root->left) - TreeHeight(root->right);
            if ( delta == 1 || delta == 0 || delta == -1 ) return true;
            return false;
        }

        Node* RotateRight(Node*& root){
            Node* x = root->left;
            root->left = x->right;
            x->right = root;
            root = x;
            return x;
        }

        Node* RotateLeft(Node*& root){
            Node* x = root->right;
            root->right = x->left;
            x->left = root;
            root = x;
            return x;
        }

        Node* insert(Node*& node, int value){
            if ( node == nullptr ) return new Node(value);
            if ( value < node->value ) node->left = insert(node->left,value);
            else if ( value > node->value ) node->right = insert(node->right,value);

            int delta = TreeHeight(node->left) - TreeHeight(node->right);
            // LL:
            if ( delta > 1 && value < node->left->value ) return RotateRight(node);
            // RR:
            if ( delta < -1 && value > node->right->value ) return RotateLeft(node);
            // LR:
            if ( delta > 1 && value > node->left->value ) {
                node->left = RotateLeft(node->left);
                return RotateRight(node);
            }
            // RL:
            if ( delta < -1 && value < node->right->value ){
                node->right = RotateRight(node->right);
                return RotateLeft(node);
            }

            return node;
        }

        Node* remove (Node*& root, int value){
            if ( root == nullptr ) return nullptr;
            
            if ( value < root->value ) root->left = remove(root->left,value);
            else if ( value > root->value ) root->right = remove(root->right,value);
            else {
                // 0 or 1 child:
                if ( !root->left ) {
                    Node* temp = root->right;
                    delete root;
                    return temp;
                }
                if ( !root->right ) {
                    Node* temp = root->left;
                    delete root;
                    return temp;
                }

                // 2 child
                Node* descendant = root->right;
                while ( descendant->left != nullptr ) descendant = descendant->left;
                root->value = descendant->value;
                root->right = remove(root->right,descendant->value);
            }

            int delta = TreeHeight(root->left) - TreeHeight(root->right);
            // LL:
            if ( delta > 1 && value < root->left->value ) return RotateRight(root);
            // RR:
            if ( delta < -1 && value > root->right->value ) return RotateLeft(root);
            // LR:
            if ( delta > 1 && value > root->left->value ) {
                root->left = RotateLeft(root->left);
                return RotateRight(root);
            }
            // RL:
            if ( delta < -1 && value < root->right->value ){
                root->right = RotateRight(root->right);
                return RotateLeft(root);
            }

            return root;
        }

        void remove (int value){ 
            root = remove(root, value);
        }
        
        void insert(int value){
            root = insert(root,value);
        }

        void printNode(int x, int h) {
            for (int i = 0; i < h; i++) 
                cout << "\t";
            cout << x << endl;
        }

        void printTree(Node* t, int h) {
            if (t == nullptr) { 
                for (int i = 0; i < h; i++)
                    cout << "\t";
                cout << "*" << endl;
                return;
            }
            printTree(t->right, h + 1);  
            printNode(t->value, h);
            printTree(t->left, h + 1); 
        }

        void drawTree(){
            printTree(root, 0);
        }
        
};

class BST{
    private:
        struct Node{
            int value;
            Node* left;
            Node* right;
            Node(int value): value(value), left(nullptr), right(nullptr) {}  
        };
        Node* root;
    public:
        Node* insert(Node* root, int value){
            if ( root == nullptr ) return new Node(value);
            if ( value < root->left->value ) root->left = insert(root->left,value);
            else if ( value > root->right->value ) root->right = insert(root->right,value);
            else {
                cout << "Duplicate error! " << endl;
            }
        }
        void insert(int value) {
            root = insert(root,value);
        }

        Node* remove(Node* root, int value){
            if ( root==nullptr ) return root;
            if ( value < root->left->value ) return remove(root->left,value);
            else if ( value > root->right->value ) return remove(root->right,value);
            else { 
                // 0 or 1 child
                if (!root->left) {
                    Node* temp = root->left;
                    delete root;
                    return temp;
                }
                if (!root->right) {
                    Node* temp = root->right;
                    delete root;
                    return temp;
                }

                // 2 child:
                Node* descendant = root->right;
                while ( descendant->left != nullptr ) descendant = descendant->left;
                root->value = descendant->value;
                root->right = remove(root->right,value);
            }
            return root;
        }
};

int main(){
    AVL tree;
    tree.insert(5);
    tree.insert(10);
    tree.insert(0);
    tree.insert(6);
    tree.insert(11);
    tree.insert(-1);
    tree.insert(9);
    tree.insert(1);
    tree.insert(2);
    tree.remove(5);
    tree.drawTree();
}