// intbst.cpp
// Implements class IntBST
// YOUR NAME(S), DATE
// Fengxun Li, 1/28/2026

#include "intbst.h"

#include <iostream>
using std::cout;

// constructor sets up empty tree
IntBST::IntBST() { 
    root=0;

}

// destructor deletes all nodes
IntBST::~IntBST() {
    clear(root);
    root=0;

}

// recursive helper for destructor
void IntBST::clear(Node *n) {
    if(n==0){
        return;
    }

    clear (n->left);
    clear(n->right);
    delete n;

}

// insert value in tree; return false if duplicate
bool IntBST::insert(int value) {
    if(root==0){
        root = new Node(value);
        return true;
    }

    return insert(value,root);
}

// recursive helper for insert (assumes n is never 0)
bool IntBST::insert(int value, Node *n) {


    if (value==n->info){
        return false; //found duplicate
    }



    if (value < n->info){//value belong to left branch
        if(n->left){//left branch exists
            return insert(value, n->left);//recurse on left part

        }
        else{//if nothing on left create a new node that connects to n
            n->left = new Node(value);
            n->left->parent=n;
            return true;
        }

    }
    else{//value belong to right branch
        if(n->right){//right branch exists
            return insert(value, n->right);//recurse on right

        }
        else{//create new node on right connects to n
            n->right=new Node(value);
            n->right->parent = n;
            return true;
        }
    }
}

// print tree data pre-order
void IntBST::printPreOrder() const {
    printPreOrder(root);
}

// recursive helper for printPreOrder()
void IntBST::printPreOrder(Node *n) const {
    if(n){
        cout<<n->info<<" ";
        printPreOrder(n->left);
        printPreOrder(n->right);

    }
}

// print tree data in-order, with helper
void IntBST::printInOrder() const {
    printInOrder(root);
}
void IntBST::printInOrder(Node *n) const {
    if(n){
        printInOrder(n->left);
        cout<<n->info<<" ";
        printInOrder(n->right);
    }
}

// prints tree data post-order, with helper
void IntBST::printPostOrder() const {
    printPostOrder(root);

}

void IntBST::printPostOrder(Node *n) const {
    if(n){
        printPostOrder(n->left);
        printPostOrder(n->right);
        cout<<n->info<<" ";
    }
}

// return sum of values in tree
int IntBST::sum() const {
    return sum(root);
}

// recursive helper for sum
int IntBST::sum(Node *n) const {
    if(n==0){
        return 0;
    }
    return n->info+sum(n->left)+sum(n->right);
}

// return count of values
int IntBST::count() const {
    return count(root);
}

// recursive helper for count
int IntBST::count(Node *n) const {
    if (n==0){
        return 0;
    }
    return 1+count(n->left)+count(n->right);
}

// IMPLEMENT THIS FIRST: returns the node for a given value or NULL if none exists
// Parameters:
// int value: the value to be found
// Node* n: the node to start with (for a recursive call)
// Whenever you call this method from somewhere else, pass it
// the root node as "n"
IntBST::Node* IntBST::getNodeFor(int value, Node* n) const{
    if(n==nullptr){
        return nullptr;
    }

    if(n->info==value){
        return n;
    }
    if(value< n ->info){
        return getNodeFor(value, n->left);
    }
    else{
        return getNodeFor(value, n->right);
    }
}

// returns true if value is in the tree; false if not
bool IntBST::contains(int value) const {
    return getNodeFor(value,root)!=0;
}

// returns the Node containing the predecessor of the given value
IntBST::Node* IntBST::getPredecessorNode(int value) const{
    Node* n =getNodeFor(value,root);
    if(n==0){
        return 0;
    }

    if(n->left!=0){
        n=n->left;
        while (n->right!=0){
            n=n->right;
        }
        return n;
    }

    Node*p=n->parent;
    while (p!=0&&n==p->left){
        n=p;
        p=p->parent;
    }
    return p;
}

// returns the predecessor value of the given value or 0 if there is none
int IntBST::getPredecessor(int value) const{
    Node*check=getPredecessorNode(value);
    if (check==nullptr){
        return 0;
    }
    return check->info;
}

// returns the Node containing the successor of the given value
IntBST::Node* IntBST::getSuccessorNode(int value) const{
    Node*n=getNodeFor(value,root);
    if(n==0){
        return 0;
    }

    if (n->right!=0){
        n=n->right;
        while (n->left!=0){
            n=n->left;
        }
        return n;
    }

    Node*p= n->parent;
    while(p!=0&&n==p->right){
        n=p;
        p=p->parent;
    }
    return p;
}

// returns the successor value of the given value or 0 if there is none
int IntBST::getSuccessor(int value) const{
    Node*check=getSuccessorNode(value);
    if (check==nullptr){
        return 0;
    }
    return check->info;
}

// deletes the Node containing the given value from the tree
// returns true if the node exist and was deleted or false if the node does not exist
bool IntBST::remove(int value){
    Node*check= getNodeFor(value,root);
    if(check==nullptr){
        return false;
    }
    //leaf or no child
    if (check->left==0&&check->right==0){
        if(check==root){
            root=nullptr;
        }

        else if(check->parent->left==check){
            check->parent->left=nullptr;
        }
        else{
            check->parent->right=nullptr;
        }

        delete check;
        return true;
        
    }
    //only left child
    else if(check->left!=0&&check->right==0){
        if(check==root){
            root=check->left;
            root->parent=0;
        }
        else if (check->parent->left==check){
            check->parent->left=check->left;
            check->left->parent=check->parent;

        }
        else{
            check->parent->right=check->left;
            check->left->parent=check->parent;
        }

        delete check;
        return true;

    }
    //only right child
    else if (check->right!=0&&check->left==0){
        if(check==root){
            root=check ->right;
            root->parent=0;

        }
        else if (check->parent->left == check){
            check->parent->left=check->right;
            check->right->parent=check->parent;
        }
        else{
            check->parent->right=check->right;
            check->right->parent=check->parent;
        }

        delete check;
        return true;
    }

    //both children
    else{
        Node*successor=getSuccessorNode(check->info);
        int successorVal=successor->info;
        
        remove(successorVal);
        check->info=successorVal;
        return true;
    }



}
