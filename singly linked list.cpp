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
			newNode->data = d; 
			newNode->next = nullptr; 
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
		
		void addToStart(int d){ 
			Node* newNode = new Node; 
			newNode->data = d; 
			newNode->next = head; //this newNode now points to the head as the newNode is now the new head 
			
			if(head == nullptr){ 
				head = newNode; 
				tail = newNode; 
				llSize++; 
			} 
			else{ 
				head = newNode; 
				llSize++; 
			} 
		} 
		
		void addAtPosition(int pos, int d){ //where pos starts from 0 like 0,1,2,.... 
			if(pos<0 || pos >llSize){ 
				cout << "Invalid index. Can't insert at " << pos << endl; 
				return; 
			} 
			pos--;	
			Node* curr = head; 
			Node* newNode = new Node; 
			newNode->data = d; 
			for(int i=0; i<pos-1; i++){curr = curr->next;}
			newNode->next = curr->next; 
			curr->next = newNode; 
			llSize++; 
		} 
			
		void deleteFromStart(){ 
			if(head == nullptr ){ 
				cout << "Can't delete from an empty linked list" << endl; 
				return; 
			} 
			Node* tempNode = head;
			head = head->next; //head is now the node that comes after head, tempNode is the ex-head 
			delete tempNode;  //the ex-head is now gone; i guess you could say it's now beheaded. sybau zuhair 
				
			if(head == tail){ 
				head = nullptr; 
				tail = nullptr; 
			} 
			llSize--; 
		} 
				
		void deleteFromEnd(){ 
			if(head == nullptr ){ 
				cout << "Can't delete from an empty linked list" << endl; 
				return; 
			} 
			Node* curr = head; 
			
			while(curr->next != tail){ //keep going until the address the of previous node != the tail 
				curr = curr->next; 
			} 
			Node* tempNode = tail; 
			curr->next = nullptr; 
			tail = curr; 
			delete tempNode; 
			
			if(head == tail){ 
				head = nullptr; 
				tail = nullptr;
			} 
			llSize--; 
		} 
			
		void deleteAtPosition(int pos){ 
			Node* curr = head; 
			Node* prev = nullptr; 
			pos--;	
			for(int i=0; i<pos; i++){ 
				prev = curr; 
				curr = curr->next; 
			} 
				
			Node* tempNode = curr; 
			prev->next = curr->next; 
			delete tempNode; 
			llSize--; 
		} 
		
		void searchElement(int val){
			Node* curr = head;
			while(curr != nullptr){
				if(curr->data == val){
					cout << "Found!" << endl;
					return;
				}
				else{
					curr = curr->next;
				}
			}
			cout << "Not found" << endl;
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
		
		void reverseLLNormal(){
			Node* curr = head;
			Node* prev = nullptr;
			Node* next = nullptr;
			
			while(curr != nullptr){
				next = curr->next;  //save whatever comes after curr
				curr->next = prev;
				prev = curr;
				curr = next;
			}
			head = prev;
		}
		
		Node* reverseLLRecursive(Node* curr){
			if(curr == nullptr || curr->next == nullptr){
				head = curr;
				return curr;
			} 
			Node* toBeHead = reverseLLRecursive(curr->next);  //reach the end then start reversal from there
			curr->next->next = curr;                          // 30->40->NULL(where 30 = curr) => 40->30 => 40->30->NULL
			curr->next = nullptr;
			return toBeHead;                                 //keep going till base case condition is true
		}
		
		Node* getNode(int pos){
			Node* curr = head;
			for(int i=0; i<pos-1; i++){
				curr = curr->next;
			}
			return curr;
		}
		
		void bubbleSort(){
			if(head == nullptr || head->next == nullptr)return; //to avoid checking an empty linked list
			
			bool swapped = false;				
			do{
				swapped = false;
				Node* prev = nullptr;
				Node* curr = head;
				
				while(curr != nullptr && curr->next != nullptr){
					Node* next = curr->next;
					if(curr->data > curr->next->data){
						if(prev == nullptr){//i.e the sorting is happening b/w the first two nodes
						head = next;
						}
						else{
							prev->next = next;
						}
						curr->next = next->next;
						next->next = curr;
						prev = next; //move the pointer forward, then continue checking from the curr node the next pass
						swapped = true;
					}
					else{
						prev = curr;
						curr = curr->next;
					}
				}
			}while(swapped == true);
		}
		
		void insertionSort(){
		    if(head == nullptr || head->next == nullptr)return;
		
		    Node* sorted = nullptr; //the left/sorted side of our linked list
		    Node* curr = head;
		
		    while(curr != nullptr){
		        Node* next = curr->next;
		        // Insert curr into the sorted portion
		        if(sorted == nullptr || curr->data < sorted->data){
		            curr->next = sorted;
		            sorted = curr;
		        }
		        else{
		            Node* prev = sorted;
		            while(prev->next != nullptr &&prev->next->data < curr->data){
		                prev = prev->next;
		            }
		            curr->next = prev->next;
		            prev->next = curr;
		        }
		
		        curr = next;
		    }
		    head = sorted;
		}
	
		void displayLL(){ 
			Node* curr = head; 
			int i=1; 
			cout << "Linked List contents: "; 
			while(curr != nullptr){ 
				cout << curr->data << "[" << i << "] "; 
				curr = curr->next; 
				i++; 
			} 
			cout << endl; 
		} 
			
		~SinglyLL(){ 
			if(head == nullptr ){ 
				cout << "Can't delete from an empty linked list" << endl; 
				return; 
			} 
			
			Node* curr = head; 
			Node* temp;
			while(curr != nullptr){ 
				temp = curr; 
				curr = curr->next; 
				delete temp; 
				llSize--; 
			} 
			cout << "All nodes deleted successfully"; 
		}
}; 

int main(){ 
	SinglyLL l1; 
	l1.addToEnd(10); 
	l1.addToEnd(20);
	l1.addToEnd(30);
	l1.addToEnd(40);
	l1.addToEnd(50);
	l1.displayLL();
	l1.reverseLLNormal();
	l1.displayLL();
	l1.reverseLLRecursive(l1.getNode(1));
	l1.displayLL();
	
	return 0; 
}