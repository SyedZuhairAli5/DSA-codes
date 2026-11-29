#include <iostream>
using namespace std;

const int MAX = 5;
int adj[MAX][MAX] = {0};

//queue
int q[50];
int front = 0, rear = 0;

void enqueue(int d){q[rear++] = d;}
int dequeue(){return q[front++];}
int peek(){return q[front];}
bool isEmpty(){return front == rear;}

void addDirEdge(int u, int v){
	adj[u][v] = 1;
}

void dispArr(){
	for(int i=0; i<MAX; i++){
		for(int j=0; j<MAX; j++){
			cout << adj[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
}

void topologicalSort(){
	front = rear = 0;
	int inDeg[MAX] = {0};
	
	for(int i=0; i<MAX; i++){       //i = starting vert
		for(int j=0; j<MAX; j++){   //j = the current vertex we are checking 
			if(adj[i][j] == 1) inDeg[j]++;
		}
	}
	
	for(int i=0; i<MAX; i++){
		if(inDeg[i] == 0) enqueue(i); //only enqueue when in-degree = 0
	}
	
	int count = 0;
	while(!isEmpty()){
		int current = dequeue();
		
		cout << current << " ";
		count++;
		
		for(int i=0; i<MAX; i++){
			if(adj[current][i] == 1){
				inDeg[i]--;
				
				if(inDeg[i] == 0) enqueue(i);
			}
		}
	}
	
	if(count != MAX) cout << "\nCycle detected! Topological sort not possible" << endl;
	else cout << "\nTopological sort completed!" << endl;
}

int main(){
	addDirEdge(0, 1);
	addDirEdge(0, 2);
	addDirEdge(1, 3);
	addDirEdge(2, 3);
	addDirEdge(3, 4);
	addDirEdge(4, 0);
	
	dispArr();
	topologicalSort();
	
	return 0;
}