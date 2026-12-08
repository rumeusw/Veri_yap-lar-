#include <iostream>
using namespace std;

struct Node{
	int data;
	struct Node* left;
	struct Node* right;

	Node(int value){
		data = value;
		left = nullptr;
		right = nullptr;
	}
};

struct Node* insert(struct Node* root, int value){
	if(root == nullptr){
		struct Node* newNode = new Node(value);
		return newNode;
	}
	if(value < root->data){//root->ledt = ksımını koymazsan baglantı olusmaz hoca
		root->left = insert(root->left, value); //aslında sol taraf bos yani
	}                                          //insert(nullptr, 30) cagırıyosun
	if(value > root->data){                    //null gelince bastaki if calisiyo
		root->right = insert(root->right, value); // ve ekleme yapabiliyor
	}
	return root; //Bütün bağlantıları korumak istiyoruz. Asıl rootu döndürüyoruz.
}

struct Node* search(struct Node* root, int value){
	if(root == nullptr){
		return root;
	}
	if(root->data == value){
		return root;
	}
	if(value < root->data){
		return search(root->left, value); //ARAMALAR KAYBOLUYOR BASA RETURN EKLEM
	}
	else{
		return search(root->right, value);
	}
}

struct Node* findMin(struct Node* root){
	if(root == nullptr){
		return nullptr;
	}
	while(root->left != nullptr){
		root = root->left;
	}
	return root;
}

int findMax(struct Node* root){
	if(root == nullptr){
		throw "Tree is empty!";
	}
	while(root->right != nullptr){
		root = root->right;
	}
	return root->data;
}

int count(struct Node* root){
	if(root == nullptr){
		return 0;
	}
	return (1 + count(root->left) + count(root->right));
	//+1 eklememizin sebebi su anda üzerinde bulundugumuz rootu da saymaktır.
}

int height(struct Node* root){
	if(root == nullptr){
		return 0;
	}
	int left = height(root->left); //LEFT BURDA RETURN SAYILARINI(1,0) TOPLUYOR
	int right = height(root->right);

	if(left > right){
		return (1+left);
	}
	else{
		return (1+right);
	}
}




//TRAVERSAL: PRE, IN, POST
void preorder(struct Node* root){
	if(root == nullptr){
		return;
	}
	cout<<root->data<<" ";
	preorder(root->left);
	preorder(root->right);
}
void inorder(struct Node* root){
	if(root == nullptr){
		return;
	}
	inorder(root->left);
	cout<<root->data<<" ";
	inorder(root->right);
}
void postorder(struct Node* root){
	if(root == nullptr){
		return;
	}
	postorder(root->left);
	postorder(root->right);
	cout<<root->data<<" ";
}



struct Node* deleteNode(struct Node* root, int value){
	if(root == nullptr){
		return nullptr;
	}

	if(value < root->data){
		root->left = deleteNode(root->left, value);
	}
	else if(value > root->data){
		root->right = deleteNode(root->right, value);
	}
	//silinecek node bulundu
	else{
		// Case 1: No children
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr; //hayatta kalan olmadıgından return null
        }

        // Case 2: Only right child
        if (root->left == nullptr) {
            struct Node* temp = root->right;
            delete root;
            return temp; //hayatta kalan temp yani sağdaki, onu return et
        }

        // Case 2: Only left child
        if (root->right == nullptr) {
            struct Node* temp = root->left;
            delete root;
            return temp; //hayatta kalan temp yani soldaki, onu return et
        }
		//case3:İki çocuğu varsa
		else{
		struct Node* temp = findMin(root->right); //sağdaki en kucuk elemanı buluyoruz. o aslında root yerine gecebilecek tek eleman.
		root->data= temp->data;//yeni rootumuz o data oluyor.
		root->right = deleteNode(root->right, temp->data); //o data sağ altta yer almaya hala devam ediyor ama biz onu roota aldık, o yüzden sağ alttaki versiyonunu silelim hocam.
		}
	}
	return root; //return root dısarda olmlaı cnku her rootun baglantııs saglanmalı
}
//Bir de burda son kısımda aramaya sağ daldan baslatıyoruz ama sonrasında saga mı sola mı gidecegine o karar veriyor icindeki karar mekanizmalarıyla.


void free(struct Node* root){
	if(root == nullptr){
		return;
	}

	free(root->left);
	free(root->right);
	delete root;
}

int main(void) {

    Node* root = NULL;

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
    Node* found = search(root, 40);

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
    free(root);

    return 0;
}