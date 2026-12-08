#include <stdio.h>
#include <stdlib.h>
struct Node{
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* CreateNode(int value){
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    if(newNode == NULL){
        fprintf(stderr, "Memory allocation failed!");
        exit(EXIT_FAILURE);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* insert(struct Node* root, int value){
    if(root == NULL){
        struct Node* newNode = CreateNode(value);
        return newNode;
    }
    if(value > root->data){
        root->right = insert(root->right, value);
    }
    if(value < root->data){
        root->left = insert(root->left, value);
    }
    return root;
}

struct Node* search(struct Node* root, int value){
    if(root == NULL){
        return NULL;
    }
    if(value == root->data){
        return root;
    }
    if(value > root->data){
        return search(root->right, value);
    }
    else{
        return search(root->left, value);
    }
}

struct Node* findMin(struct Node* root){
    if(root == NULL){
        return NULL;
    }
    while(root->left != NULL){
        root = root->left;
    }
    return root;
}

int findMax(struct Node* root){
    if(root == NULL){
        return 0;
    }
    while(root->right != NULL){
        root = root->right;
    }
    return root->data;
}

int count(struct Node* root){
    if(root == NULL){
        return 0;
    }
    int left = count(root->left);
    int right = count(root->right);

    return (1+left+right);
}

int height(struct Node* root){
    if(root == NULL){
        return 0;
    }
    int left = height(root->left);
    int right = height(root->right);

    if(right > left){
        return (right+1);
    }
    else{
        return (left+1);
    }
}

void preorder(struct Node* root){
    if(root == NULL){
        return;
    }
    printf("%d", root->data);
    preorder(root->left);
    preorder(root->right);
}
void inorder(struct Node* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);
    printf("%d", root->data);
    inorder(root->right);
}
void postorder(struct Node* root){
    if(root == NULL){
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d", root->data);
}

struct Node* deleteNode(struct Node* root, int value){
    if(root == NULL){
        return NULL;
    }

    if(value < root->data){
		root->left = deleteNode(root->left, value);
	}
	else if(value > root->data){
		root->right = deleteNode(root->right, value);
	}
    //root bulundu
    else{
        //solda cocugu varsa
        if(root->right == NULL){
            struct Node* temp = root->left;
            free(root);
            return temp;
        }
        //sağda çocuğu varsa
        if(root->left == NULL){
            struct Node* temp = root->right;
            free(root);
            return temp;
        }
        //iki cocugu varsa
        if(root->left != NULL && root->right != NULL){
            struct Node* temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }
    return root;
}

void freeNode(struct Node* root){
    if(root == NULL){
        return;
    }

    freeNode(root->left);
    freeNode(root->right);
    free(root);
}

int main(void) {

    struct Node* root = NULL;

    // Insert nodes
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder: ");
    inorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\n\nNode count: %d", count(root));
    printf("\nTree height: %d", height(root));
    printf("\nMaximum value: %d", findMax(root));

    // Search
    struct Node* found = search(root, 40);

    if (found != NULL) {
        printf("\nFound: %d", found->data);
    }
    else {
        printf("\nNode not found!");
    }

    // Remove node 30
    root = deleteNode(root, 30);

    printf("\n\nAfter removing 30: ");
    inorder(root);

    printf("\n");

    // Release memory
    freeNode(root);

    return 0;
}