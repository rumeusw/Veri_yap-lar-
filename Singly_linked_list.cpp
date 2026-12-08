#include <iostream>
using namespace std;

struct Node{
    int data;
    struct Node* next;

    Node(int value){
        data = value;
        next = nullptr;
    }
};

void append(struct Node** head, int value){
    struct Node* newNode = new Node(value);
    if(*head == nullptr){
        *head = newNode;
        return;
    }
    struct Node* current = *head;
    while(current->next != nullptr){
        current = current->next;
    }
    current->next = newNode;
}

void insertAtPosition(struct Node** head, int value, int position){
    struct Node* newNode = new Node(value);
    if(position == 0){
        newNode->next = *head;
        *head = newNode;
        return;
    }
    struct Node* current = *head;

    for(int i=0; i<position-1; i++){
        current= current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

void display(struct Node* head){
    struct Node* current = head;

    while(current != nullptr){
        cout<<current->data<<" ";
        current = current->next;
    }
}

void freeList(struct Node* head){
    struct Node* current = head;

    while(current != nullptr){
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    struct Node *head = nullptr;

    append(&head, 10);
    append(&head, 20);
    append(&head, 30);

    printf("Before insertion:\n");
    display(head);

    insertAtPosition(&head, 25, 2);

    printf("After insertion:\n");
    display(head);

    freeList(head);

    return 0;
}