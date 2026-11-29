#include <iostream>
using namespace std;

struct Node{
	int data;
	Node* next;	
};

class QueueLL{
	private:
		Node* front;  //head
		Node* rear;  //tail
		
	public:
		QueueLL(){
			front = nullptr;
			rear = nullptr;
		}
		
		void enqueue(int d){
			Node* newNode = new Node;
			newNode->data = d;
			newNode->next = nullptr;
			
			if(front == nullptr){
				front = newNode;
				rear = newNode;
			}
			else{
				rear->next = newNode;
				rear = newNode;
			}
		}
		
		void dequeue(){
			if(front == nullptr){return;}
			Node* temp = front;
			front = front->next;
			delete temp;
			
			if(front == nullptr){rear = nullptr;}
		}
		
		void display(){
			if(front == nullptr)return;
			Node* curr = front;
			cout << "QueueLL contents: ";
			while(curr != nullptr){
				cout << curr->data << " ";
				curr = curr->next;
			}
			cout << endl;
		}
};

class CircularQ{
	private:
		int arr[5];
		int front; //where to remove from
		int rear;  //where to add from
		int size;
		
	public:
		CircularQ(){
			front = -1;
			rear = -1;
			size = sizeof(arr)/sizeof(arr[0]);
		}
		
		bool isFull(){
			if((rear+1)%size == front){
				cout << "Queue full" << endl;
				return true;	
			}
			else{return false;}		
		}
		
		bool isEmpty(){
			if(front == -1){
				cout << "Queue empty" << endl;
				return true;
			}
			else{return false;}
		}
		
		void enqueue(int d){
			if(isFull())return;
			if(front == -1){
				front = 0;
				rear = 0;
			}
			else{
				rear = (rear+1)%size;
			}
			arr[rear] = d;
		}
		
		void dequeue(){
			if(isEmpty())return;
			
			if(front == rear){
				front = -1;
				rear = -1;
			}
			else{
				front = (front+1)%size;
			}
		}
		
		int peek(){return arr[front];}
		
		void display(){
			if(isEmpty())return;
			
			cout << "CircularQ contents:";
			int i = front;
			while(true){
				cout << arr[i] << " ";
				if(i == rear)break;
				i = (i+1)%size;
			}
			cout << endl;
		}
};

class Queue{
	private:
		int arr[5];
		int front; //where to remove from
		int rear;  //where to add from
		int size;
		
	public:
		Queue(){
			front = 0;
			rear = -1;
			size = sizeof(arr)/sizeof(arr[0]);
		}
		
		bool isFull(){
			if(rear == size-1){
				cout << "Queue full" << endl;
				return true;	
			}
			else{return false;}		
		}
		
		bool isEmpty(){
			if(front > rear){
				cout << "Queue empty" << endl;
				return true;
			}
			else{return false;}
		}
		
		void enqueue(int d){
			if(isFull())return;
			rear++;
			arr[rear] = d;
		}
		
		void dequeue(){
			if(isEmpty())return;
			front++;
		}
		
		int peek(){return arr[front];}
		
		void display(){
			if(isEmpty())return;
			cout << "Queue contents: ";
			for(int i=front; i<=rear; i++){
				cout << arr[i] << " ";
			}
			cout << endl;
		}
};

int main(){
	Queue q1;
	q1.dequeue();
	q1.enqueue(5);  //at the front of the line
	q1.enqueue(4);
	q1.enqueue(6);  //at the back of the line
	cout << q1.peek() << endl;
	q1.display();
	
	QueueLL q2;
	q2.enqueue(7);
	q2.enqueue(2);
	q2.enqueue(8);
	q2.dequeue();
	q2.display();
	q2.dequeue();
	q2.dequeue();
	q2.display();
	
	CircularQ q3;
	q3.enqueue(1);
	q3.enqueue(2);
	q3.enqueue(3);
	q3.enqueue(5);
	q3.enqueue(1);
	q3.dequeue();
	q3.enqueue(1);
	q3.display();
	
	return 0;
}