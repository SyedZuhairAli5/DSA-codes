#include <iostream>
#include <string>
using namespace std;

struct Node{
	char data;
	Node* next;	
};

class Stack{
	private:
		Node* top;
	
	public:
		Stack(){
			top = nullptr;
		}
		
		void push(char d){
			Node* newNode = new Node;
			newNode->data = d;
			newNode->next = nullptr;
			
			if(top == nullptr){
				top = newNode;
			}
			else{
				newNode->next = top;
				top = newNode;
			}
		}
		
		char pop(){
			if(isEmpty())return '\0';
			char val = top->data;
			Node* temp = top;
			top = top->next;
			delete temp;
			return val;
		}
		
		char peek(){
			if(isEmpty())return '\0';
			return top->data;
		}
		
		bool isEmpty(){
			if(top == nullptr){return true;}
			else{return false;}
		}
		
		void displayStack(){
			Node* curr = top;
			cout << "Stack: ";
			while(curr != nullptr){
				cout << curr->data;
				curr = curr->next;
			}
			cout << endl << "-----------------------------" << endl;
		}
		
		~Stack(){
			while(!isEmpty()){pop();}
		}
};

int operatorPrecedence(char op){
	if(op == '+' || op == '-'){return 1;}
	else if(op == '*' || op == '/'){return 2;}
	else if(op == '^'){return 3;}
	return 0;
}

string intfixToPostfix(string expression){
	Stack stack;
	string postfix = "";
	//operands like A,B,C... go into the postfix string directly, while operators like +,-,*,/ go into the stack first THEN postfix in the end
	for(int i=0; i<expression.length(); i++){
		char ch = expression[i];
		
		if(ch >= 'A' && ch <= 'Z'){
			postfix += ch; //the letter is added to the postfix string
		} 
		else if(ch == '('){
			stack.push(ch);
		}
		else if(ch == ')'){
			while(stack.peek() != '('){
				postfix += stack.pop();
			}
			stack.pop(); //remove the (
		}
		else{
			while(!stack.isEmpty() && operatorPrecedence(stack.peek()) >= operatorPrecedence(ch)){
				postfix += stack.pop();
			}
			cout << ch << " moved into the stack" << endl;
			stack.push(ch);
		}
		cout << "Postfix: " << postfix << endl;
		stack.displayStack();
	}
	while(!stack.isEmpty()){postfix += stack.pop();}
	return postfix;
}

int main(){
	string infix = "(A+B)";
	cout << infix << endl << endl;
	string postfix = intfixToPostfix(infix);
	cout << "Final postfix: " << postfix;
	return 0;
}