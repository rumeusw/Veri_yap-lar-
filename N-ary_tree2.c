//İKİNCİ DENEYİSİM HOCAM
#include <stdio.h>
#include <stdlib.h>

struct Node{
    int data;
    struct Node* first_child;
    struct Node* next_sibling;
};

struct Node* createNode(int value){
    struct Node* newNode = malloc(sizeof(struct Node));
    if(newNode == NULL){
        exit(EXIT_FAILURE);
    }
    newNode->data = value;
    newNode->next_sibling = NULL;
    newNode->first_child = NULL;
    return newNode;
}

struct Node* add_Node(struct Node* parent, int value){
    if(parent == NULL){
        return NULL;
    }
    struct Node* newNode = createNode(value);
    struct Node* current = parent->first_child;
    if(parent->first_child == NULL){
        parent->first_child = newNode;
        return newNode;
    }
    else{
        while(current->next_sibling != NULL){
            current = current->next_sibling;
        }
        current->next_sibling = newNode;
    }
    return newNode;
}

struct Node* search(struct Node* root, int value){
    if(root == NULL){
        return NULL;
    }

    if(root->data == value){
        return root;
    }
    struct Node* current = root->first_child;
    while(current != NULL){
        struct Node* result = search(current, value);
        if(result != NULL){
            return result;
        }
        current = current->next_sibling;
    }
    return NULL;
}

void free_subtree(struct Node* root){
    if(root == NULL){
        return;
    }

    struct Node* current = root->first_child;
    while(current != NULL){
        struct Node* temp = current->next_sibling;
        free_subtree(current);
        current = temp;
    }
    free(root);
}

int remove_node(struct Node* parent, int value){
    if(parent == NULL){
        return 0;
    }
    //ONCE BAGLANTILARI HALLEDELİM:
    struct Node* current = parent->first_child;
    struct Node* previous = NULL;
    while(current != NULL){
        if(current->data == value){
            parent->first_child = current->next_sibling;
        }
        else{
            previous->next_sibling = current->next_sibling;
        }
    }
    //Baglantıları kopardık. sonuncuyu da koparak
    current->next_sibling = NULL;
    free_subtree(current);
    return 1;
}

//TRAVERSALLER:
void preOrder(struct Node* root){
    if(root == NULL){
        return;
    }
    printf("%d ", root->data);
    struct Node* current = root->first_child;
    while(current != NULL){
        preOrder(current);
        current = current->next_sibling;
    }
}
void postOrder(struct Node* root){
    if(root == NULL){
        return;
    }
    struct Node* current = root->first_child;
    while(current != NULL){
        postOrder(current);
        current = current->next_sibling;
    }
    printf("%d ", root->data);
}

int count_child(struct Node* root){
    if(root == NULL){
        return 0;
    }
    int count = 0;
    struct Node* current = root->first_child;
    while(current != NULL){
        count++;
        current = current->next_sibling;
    }
    return count;
}

void print_node(struct Node* root, int level){
    if(root == NULL){
        return;
    }
    for(int i=0; i<level; i++){
        printf("   ");
    }
    printf("|--%d\n", root->data);
    struct Node* current = root->first_child;
    while(current != NULL){
        print_node(current, level+1);
        current = current->next_sibling;
    }
}

void free_tree(struct Node* root){
    free_subtree(root);
}

int main(void){
    struct Node* root = createNode(10);
    struct Node* first = add_Node(root, 20);
    add_Node(root, 30);
    add_Node(first, 40);

    printf("Agac:\n");
    print_node(root, 0);
    printf("\n");

    printf("Preorder: ");
    preOrder(root);
    printf("\nPostorder: ");
    postOrder(root);
    printf("\n");

    printf("Kokun cocuk sayisi: %d\n", count_child(root));
    printf("40 arama sonucu: %s\n",
           search(root, 40) != NULL ? "bulundu" : "bulunamadi");

    free_tree(root);
    return EXIT_SUCCESS;
}
