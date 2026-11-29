#include <iostream>
using namespace std;

const int MAX = 4;
int adj[MAX][MAX] = {0};

//custom queue
int q[50];
int front = 0, rear = 0;

void enqueue(int d){q[rear++] = d;}
int dequeue(){return q[front++];}
int peek(){return q[front];}
bool isEmpty(){return front == rear;}

void addEdge(int u, int v){  
	adj[u][v] = 1;
	adj[v][u] = 1;	
}

void dispAdjMatrix(int adj[MAX][MAX]){
	for(int i=0; i<MAX; i++){
		for(int j=0; j<MAX; j++){
			cout << adj[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
}

void BFS(int start){
	front = rear = 0;
	
	bool visited[MAX] = {false};
	visited[start] = true;
	enqueue(start);
	
	while(!isEmpty()){
		int current = peek();
		dequeue();
		
		cout << current << " ";
		
		for(int i=0; i<MAX; i++){
			if(adj[current][i] == 1 && !visited[i]){  //if an edge exists b/w the current vertex and the i  AND that the i vertex hasn't been visited before
				visited[i] = true;
				enqueue(i);	
			}
		}
	}	
}

void recursiveDFS(int current, bool visited[]){
	visited[current] = true;
	cout << current << " ";
	
	for(int i=0; i<MAX; i++){
		if(adj[current][i] == 1 && !visited[i]) recursiveDFS(i, visited);  //in the recursive call, send I if the edge exists and not visited, AND the visited boolean array
	}
}

bool isCycle(int current, int parent, bool visited[]){
	visited[current] = true;

	for(int i=0; i<MAX; i++){
		if(adj[current][i] == 1){  //if edge exists b/w current and i
		
			if(!visited[i]){
				if(isCycle(i, current, visited))  //parent = one vertex before i; eg: 1's parent is 0
					return true;
			}
			else if(i != parent)   
				return true;
		}
	}
	return false;
}

bool hasCycle(){
	bool visited[MAX] = {false};
	
	for(int i=0; i<MAX; i++){
		if(!visited[i]){
			if(isCycle(i, -1, visited))
				return true;
		}
	}
	
	return false;
}

int main(){
	addEdge(0,1);
	addEdge(0,2);
	addEdge(1,3);
	addEdge(2, 3);
	
	dispAdjMatrix(adj);
	BFS(0);
	cout << endl;
	bool visited[MAX] = {false};
	recursiveDFS(0, visited);
	cout << endl << hasCycle(); //1 = has cycle, 0 = no cycle
	
	return 0;
}