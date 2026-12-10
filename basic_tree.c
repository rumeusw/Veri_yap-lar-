#include <stdio.h>
#include <stdlib.h>

struct Node{
    int data;
    struct Node* left_child;
    struct Node* right_child;
};

struct Node* createNode(int value){
    struct Node* newNode = malloc(sizeof(struct Node));
    
    if(newNode == NULL){
        printf("Node olusturulamadı dostum.\n");
        return NULL;
    }
    newNode->data = value;
    newNode->left_child = NULL;
    newNode->right_child = NULL;
    return newNode;
}

void preOrder(struct Node* root){
    if(root == NULL){
        return;
    }
    printf("%d ", root->data);
    preOrder(root->left_child);
    preOrder(root->right_child);
}
void inOrder(struct Node* root){
    if(root == NULL){
        return;
    }
    inOrder(root->left_child);
    printf("%d ", root->data);
    inOrder(root->right_child);
}
void postOrder(struct Node* root){
    if(root == NULL){
        return;
    }
    postOrder(root->left_child);
    postOrder(root->right_child);
    printf("%d ", root->data);
}

int main(){
    printf("calıstı knk");
    return 0;
}
