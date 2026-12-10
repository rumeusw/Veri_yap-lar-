#include <iostream>
using namespace std;

struct Node{
    int data;
    struct Node* left_child;
    struct Node* right_child;
};

struct Node* createNode(int value){
    struct Node* newNode = (struct Node*) malloc(sizeof( struct Node));
    if(newNode == nullptr){
        printf("Node olusturulamadı dostum");
        return nullptr;
    }
    newNode->data = value;
    newNode->left_child = nullptr;
    newNode->right_child = nullptr;
    return newNode;
}

void preOrder(struct Node* root){
    if(root == nullptr){
        return;
    }

    cout<<root->data<<" ";
    preOrder(root->left_child);
    preOrder(root->right_child);
}

void inOrder(struct Node* root){
    if(root == nullptr){
        return;
    }

    inOrder(root->left_child);
    cout<<root->data<<" ";
    inOrder(root->right_child);
}

void postOrder(struct Node* root){
    if(root == nullptr){
        return;
    }

    postOrder(root->left_child);
    postOrder(root->right_child);
    cout<<root->data<<" ";
}

int main(){
    cout<<"calıstı kanka";
    return 0;
}