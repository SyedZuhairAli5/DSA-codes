#include <iostream>
using namespace std;

struct Node{
	int data;
	Node* left;
	Node* right;
	
	Node(int d): data(d), left(nullptr), right(nullptr){}	
};

Node* insertNode(Node* root, int d){
	if(root == nullptr)
		return new Node(d); //if we reached the lowest part of the tree, add the node here
	if(d < root->data)
		root->left = insertNode(root->left, d);  //small val, go left
	else if(d > root->data)
		root->right = insertNode(root->right, d);  //big val, go right
		
	return root;
}

void dispTreeInOrder(Node* n){
	if(n == nullptr)return;
	dispTreeInOrder(n->left);
	cout << n->data << " ";
	dispTreeInOrder(n->right);
}

int countNodes(Node* n){
	if(n == nullptr)return 0;
	return 1 + countNodes(n->left) + countNodes(n->right);
}

int height(Node* n){
	if(n == nullptr)return -1;
	
	int leftH = height(n->left);
	int rightH = height(n->right);
	
	if(leftH > rightH){return 1 + height(n->left);}
	else{return 1 + height(n->right);}		
}

Node* findMin(Node* root){
	if(root == nullptr)return nullptr;
	while(root->left != nullptr){root = root->left;}
	return root; //the smallest node starting from the node passed in the function
}

Node* findMax(Node* root){
	if(root == nullptr)return nullptr;
	while(root->right != nullptr){root = root->right;}
	return root; //the largest ndoe starting from the node passed in the function
}

Node* findSuccessor(Node* root, int d){
	Node* successor = nullptr; 
	
	while(root != nullptr){
		if(d < root->data){  //possible big buy here, save and then check on the left
			successor = root;
			root = root->left;
		}
		else if(d > root->data){  //no big guy here, keep searching this branch's right for possible big guy
			root = root->right;
		}
		else{
			if(root->right != nullptr)  //any of these above conds fail, then check the min of the right branch
				successor = findMin(root->right);
			break;
		}
	}
	
	return successor;
}

Node* findPredecessor(Node* root, int d){
	Node* predecessor = nullptr;
	
	while(root != nullptr){
		if(d > root->data){  //possible small guy here, save and then check in the right branch
			predecessor = root;
			root = root->right;
		}
		else if(d < root->data){ //no small guy here, keep checking to the left for possible small guy
			root = root->left;
		}
		else{
			if(root->left != nullptr)
				predecessor = findMax(root->left);
			break;
		}
	}
	
	return predecessor;
}

bool searchTree(Node* root, int d){
	if(root == nullptr)return false;
	if(root->data == d)return true;
	if(d < root->data)return searchTree(root->left, d);
	return searchTree(root->right, d);
}

Node* deleteNode(Node* root, int d){
	if(root == nullptr)return nullptr; //no node found
	
	if(d < root->data)
		root->left = deleteNode(root->left, d);
	else if(d > root->data)
		root->right = deleteNode(root->right, d);
		
		
	else{
		if(root->left == nullptr){   //case 2: right child; maintain the link to remaining nodes cuh
			Node* temp = root->right;
			delete root;
			return temp;
		}
		else if(root->right == nullptr){  //case 3: left child
			Node* temp = root->left;
			delete root;
			return temp;
		}
		else{  //case 4: two children
			Node* temp = findMin(root->right);  //find the successor of the root node
			root->data = temp->data;
			root->right = deleteNode(root->right, temp->data);
		}	
	}
	
	return root;
}

int main(){
	Node* root = nullptr;
	root = insertNode(root, 50);
	root = insertNode(root, 30);
	root = insertNode(root, 70);
	root = insertNode(root, 20);
	root = insertNode(root, 40);
	root = insertNode(root, 60);
	root = insertNode(root, 80);
	dispTreeInOrder(root);
	root = deleteNode(root ,80);
	cout << endl;
	dispTreeInOrder(root);
	cout << endl << countNodes(root);
	cout << endl << height(root);
	cout << endl << findSuccessor(root ,50)->data;
	cout << endl << findPredecessor(root ,60)->data;
	
	return 0;
}