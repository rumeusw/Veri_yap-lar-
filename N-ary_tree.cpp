#include <iostream>
using namespace std;

struct Node{
    int data;
    struct Node* first_child;
    struct Node* next_sibling;
};

struct Node* createNode(int value){
    struct Node* newNode = new Node;
    if(newNode == nullptr){
        exit(1);
    }
    newNode->data = value;
    newNode->first_child = nullptr;
    newNode->next_sibling = nullptr;
    return newNode;
}

struct Node* add_tree(struct Node* parent, int value){
    struct Node* newNode = createNode(value);
    if(parent == nullptr){
        return nullptr;
    }

    if(parent->first_child == nullptr){
        parent->first_child = newNode;
        return newNode;
    }
    else{
        struct Node* current = parent->first_child;
        while(current->next_sibling != nullptr){
            current = current->next_sibling;
        }
        current->next_sibling = newNode;
        return newNode;
    }
}

struct Node* search(struct Node* root, int value){
    if(root == nullptr){
        return nullptr;
    }
    if(root->data == value){
        return root;
    }

    struct Node* current = root->first_child;
    while(current != nullptr){
        struct Node* result = search(current, value);
        if(result != nullptr){
            return result;
        }
        current = current->next_sibling;
    }
    return nullptr;
}

void free_subtree(struct Node* root){
    if(root == nullptr){
        return;
    }
    struct Node* current = root->first_child;
    while(current != nullptr){
        struct Node* temp = current->next_sibling;
        delete current;
        current = temp;
    }
    delete root;
}

int remove_node(struct Node* parent, int value){
    if(parent == nullptr){
        return 0;
    }

    struct Node* current = parent->first_child;
    struct Node* previous = nullptr;
    while(current != nullptr){
        if(current->data == value){
            parent->first_child = current->next_sibling;
        }
        else{
            previous->next_sibling = current->next_sibling;
        }
    }
    current->next_sibling = nullptr;
    free_subtree(current);
    return 1;
}

//TRAVERSALLER:

void preOrder(struct Node* root){
    if(root == nullptr){
        return;
    }

    cout<<root->data<<" ";
    struct Node* current = root->first_child;
    while(current != nullptr){
        preOrder(current);
        current = current->next_sibling;
    }
}
void postOrder(struct Node* root){
    if(root == nullptr){
        return;
    }

    struct Node* current = root->first_child;
    while(current != nullptr){
        preOrder(current);
        current = current->next_sibling;
    }
    cout<<root->data<<" ";
}

int count(struct Node* root){
    if(root == nullptr){
        return 0;
    }
    int count = 0;
    struct Node* current = root->first_child;
    while(current != nullptr){
        count++;
        current = current->next_sibling;
    }
    return count;
}
void print_tree(struct Node* root, int level){
    if(root == nullptr){
        return;
    }
    for(int i=0; i<level; i++){
        cout<<"    ";
    }
    cout<<"|--"<<root->data<<endl;

    struct Node* current = root->first_child;
    while(current != nullptr){
        print_tree(current, level+1);
        current = current->next_sibling;
    }
}

void free_tree(struct Node* root){
    free_subtree(root);
}

int main(){
    cout<< "Calıstı kanka."<<endl;
    return 0;
}