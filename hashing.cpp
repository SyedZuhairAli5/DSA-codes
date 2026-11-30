#include <iostream>
using namespace std;

const int SIZE = 10;
int hashFunc(int key){return key%SIZE;}

struct Node{
	int data;
	Node* next;	
};

Node* hashTableLL[SIZE] = {nullptr};  //hash table with each row being a linked list

void insert(int key){
	int index = hashFunc(key);
	Node* newNode = new Node;
	newNode->data = key;
	newNode->next = hashTableLL[index];
	hashTableLL[index] = newNode;
}

bool searchHTLL(int sKey){
	int index = hashFunc(sKey);
	Node* temp = hashTableLL[index]; //search the LL at this index
	
	while(temp != nullptr){
		if(temp->data == sKey) return true;
		temp = temp->next;
	}
	return false;
}

void dispHTLL(){
	for(int i=0; i<SIZE; i++){
		Node* temp = hashTableLL[i];
		if(temp != nullptr){
			while(temp != nullptr){
				cout << temp->data << " ";
				temp = temp->next;
			}
			cout << endl;
		}
	}
}

int main(){
	int hashTable[SIZE] = {0};
	int ids[] = {23, 47, 62, 35, 24, 33, 10, 20};
	int idSize = sizeof(ids)/sizeof(ids[0]);
	
	for(int i=0; i<idSize; i++){
		insert(ids[i]);
		int key = ids[i];
		int index = hashFunc(key);
		hashTable[index] = key;
		cout << key << " Inserted at " << index << endl;
	}
	
	//searching
	int searchKey = 47;
	int index = hashFunc(searchKey);
	if(hashTable[index] == searchKey) cout << "Found at index " << index << endl;
	else cout << "NOT FOUND :(" << endl;
	
	cout << searchHTLL(33) << endl;
	dispHTLL();
	
	return 0;	
}