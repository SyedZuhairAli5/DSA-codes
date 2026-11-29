#include <iostream>
using namespace std;

struct Node{
	int data;
	Node* next;
};

class CircularLL{
	private:
		Node* head; 
		Node* tail;
		int llSize;
		
	public:
		CircularLL(){
			head = nullptr;
			tail = nullptr;
			llSize = 0;
		}
		
		void addToEnd(int d){
			Node* newNode = new Node;
			newNode->data = d;
			
			if(head == nullptr){
				head = newNode;
				tail = newNode;
				tail->next = head;
			}
			else{
				newNode->next = head;  //since newNode is becoming the tail, it must point to head to ensure the circular LL tail points to the head
				tail->next = newNode;  //the old tail now points to newNode as the newNode is now the new tail
				tail = newNode; //newNode takes the position as tail
			}
			llSize++;
		}
		
		void addToStart(int d){
			Node* newNode = new Node;
			newNode->data = d;
			newNode->next = head; //since the newNode is becoming the head
			
			if(head == nullptr){
				head = newNode;
				tail = newNode;
				tail->next = head;	
			}
			else{
				head = newNode;
				tail->next = head;
			}
			llSize++;
		}
		
		void addAtPosition(int pos, int d){
			if(pos<0 || pos>llSize){
				cout << "Invalid index. Cannot insert at " << pos << endl;
				return;
			}
			
			if(pos==0){
				addToStart(d);
				return;
			}
			else if(pos==llSize){
				addToEnd(d);
				return;
			}
			
			Node* curr = head; //to track where to insert this new node
			Node* newNode = new Node;
			newNode->data = d;
			
			for(int i=0; i<pos-1; i++){curr = curr->next;}
			newNode->next = curr->next;
			curr->next = newNode;
			llSize++;
		}
		
		void deleteFromEnd(){
			if(head == nullptr){
				cout << "Cannot delete from an empty linked list" << endl;
				return;
			}
			
			Node* curr = head;
			while(curr->next != tail){curr = curr->next;}	//to reach the 2nd last node
			Node* temp = tail;
			tail = curr;
			delete temp;
			tail->next = head;
			
			if(head == tail){
				head = nullptr;
				tail = nullptr;
			}
			llSize--;
		}
		
		void deleteFromStart(){
			if(head == nullptr){
				cout << "Cannot delete from an empty linked list" << endl;
				return;
			}
			
			Node* temp = head;
			head = head->next;
			delete temp;
			tail->next = head;
			
			if(head == tail){
				head = nullptr;
				tail = nullptr;
			}
			llSize--;
		}
		
		void deleteAtPosition(int pos){
			if(head == nullptr){
				cout << "Cannot delete from an empty linked list" << endl;
				return;
			}
			else if(pos<0 || pos>=llSize){
				cout << "Invalid index. Cannot delete from " << pos << endl;
				return;
			}
			
			if(pos == 0){
				deleteFromStart();
				return;
			}
			else if(pos == llSize-1){
				deleteFromEnd();
				return;
			}
			
			Node* curr = head;
			Node* prev = nullptr;
		
			for(int i=0; i<pos; i++){
				prev = curr;
				curr = curr->next;
			}
			
			Node* temp = curr;
			prev->next = curr->next;
			delete temp;
			llSize--;
		}
		
		void displayLL(){
			Node* curr = head;
			int i=0;
			if(head == nullptr){
				cout << "Can't display an empty linked list" << endl;
				return;
			}
			
			cout << "Circular Linked List Contents: ";
			do{
				cout << curr->data << "[" << i <<"] ";
				curr = curr->next;
				i++;
			}while(curr != head);
			cout << "| Size = " << llSize << endl;
		}
		
		~CircularLL(){
			if(head == nullptr){
				cout << "Cannot delete from an empty linked list" << endl;
				return;	
			}
			
			Node* curr = head;
			Node* temp;
						
			do{
				temp = curr;
				curr = curr->next;
				delete temp;
				llSize--;
			}while(llSize > 0);
			cout << "All nodes deleted successfully" << endl;  //won't have to worry about tail->next = head here because it's the end of the pgroam
		}
};

int main(){
	CircularLL c1;
	c1.displayLL();
	c1.addToEnd(5);
	c1.addToEnd(3);
	c1.addToStart(15);
	c1.displayLL();
	c1.addAtPosition(1, 6);
	c1.displayLL();
	c1.addAtPosition(0, 12);
	c1.addAtPosition(4, 4);
	c1.displayLL();
	c1.deleteFromEnd();
	c1.displayLL();
	c1.deleteFromStart();
	c1.displayLL();
	c1.deleteAtPosition(2);
	c1.displayLL();
	
	return 0;
}