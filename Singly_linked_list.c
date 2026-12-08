#include <stdio.h>
#include <stdlib.h> //malloc için

struct Node{
	int data;
	struct Node* next;
};

struct Node* crateNode(int data){
	struct Node* newNode= malloc(sizeof(struct Node));
	newNode->data = data;
	newNode->next=NULL;
	return newNode; //BUNU UNUTMAA
}
void append(struct Node** head, int data){
    struct Node* newNode = crateNode(data);

    if(*head == NULL){
        *head = newNode;
        return;
    }
    struct Node* current = *head;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = newNode;
}
void insertAtPosition(struct Node** head, int data, int position){
    struct Node* newNode = crateNode(data);
    if(position == 0){
        *head = newNode;
        return;
    }
    struct Node* current = *head;
    for(int i=0; i < position-1; i++){
        current = current->next;
    }

    if(current == NULL){ //Liste boşsa veya positionu fazla soylediyse,  araya ekleyemeyiz direk yeniyi freeledik
		printf("error");
		free(newNode);
		return;
	}

    newNode->next = current->next;
    current->next = newNode;
}
void display(struct Node *head){
	struct Node* current = head;

    while(current != NULL){
        printf("%d", current->data);
        current = current->next;
    }
    printf("NULL");
}
void freeList(struct Node *head){
	struct Node* current = head;

    while(current!= NULL){
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    struct Node *head = NULL;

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