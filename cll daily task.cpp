#include <iostream> 
using namespace std; 

struct Node{ 
	int data; 
	Node* next; // pointer to the next node 
}; 

class SinglyLL{ 
	private: 
		Node* head; //first node 
		Node* tail; //last node 
		int llSize;
		 
	public: 
		SinglyLL(){ 
			head = nullptr; 
			tail = nullptr; //since initially the LL will be empty, we have to ensure head and tail point to nullptr 
			llSize = 0; 
		} 
		
		void addToEnd(int d){ //the data of the node will be d 
			Node* newNode = new Node; 
			newNode->data = d; newNode->next = nullptr; 
			if(head == nullptr){ 
				head = newNode; 
				tail = newNode; 
				llSize++; 
			} 
			else{ 
				tail->next = newNode; //the old tail will now point to the new tail 
				tail = newNode; //this is now the new tail, the line above made sure that the ex-tail now points to the new guy here in this line 
				llSize++; 
			} 
		} 
				
		void rotateLL(int k){
			for(int i=0; i<k; i++){
				Node* curr = head;
				while(curr->next != tail){curr = curr->next;} //to get the 2nd last node
				tail->next = head;
				head = tail;
				tail = curr;
				tail->next = nullptr;
			}
		}
			
		void displayLL(){ 
			Node* curr = head; 
			int i=0; 
			cout << "Linked List contents: "; 
			while(curr != nullptr){ 
				cout << curr->data << "[" << i << "] "; 
				curr = curr->next; 
				i++; 
			} 
			cout << endl; 
		} 
}; 

int main(){ 
	SinglyLL l1; 
	l1.addToEnd(1); 
	l1.addToEnd(2);
	l1.addToEnd(3);
	l1.addToEnd(4);
	l1.addToEnd(5);
	l1.displayLL();
	l1.rotateLL(2);
	l1.displayLL();
	
	return 0; 
}