#include <iostream>
using namespace std;

const int INF = 9999;
const int MAX = 6;
int adj[MAX][MAX] = {0};

struct Edge{
	int u, v, w;
};

void addWEdge(int u, int v, int w){
	adj[u][v] = w;
	adj[v][u] = w;
}


//V.IMP NOTE: prim's algorithm doesn't mean each vertex has to sequentially connect with the next vertex you NIKAMMMAH 
void prims(){  //very similar to dijkstra
	int key[MAX] = {0};  //cheapest edge currently available to connect each vertex to the MST
	bool visited[MAX] = {false};  //whether a vert is already in our MST
	int parent[MAX] = {0};   //which vertex connected it to the MST
	
	for(int i=0; i<MAX; i++){
		key[i] = INF;
		parent[i] = -1;
	}
	
	key[0] = 0;  //start from vertex 0
		
	for(int i=0; i<MAX; i++){
		int minKey = INF;
		int current = -1;
		
		for(int j=0; j<MAX; j++){
			if(!visited[j] && key[j] < minKey){
				minKey = key[j];
				current = j;
			}
		}
		
		if(current == -1) break;
		visited[current] = true;
		
		for(int j=0; j<MAX; j++){
			if(adj[current][j] != 0 && !visited[j]){  //check if the adj[curr][j] has an edge and hasn't been visited yet
				if(adj[current][j] < key[j]){  //if the current edge's weight is smaller than the previous one saved at key[j] or something
					key[j] = adj[current][j];
					parent[j] = current;
				}
			}
		}
	}
	
	int totalWeight = 0;
	cout << "Minimum Spanning Tree" << endl;
	
	for(int i=0; i<MAX; i++){
		if(parent[i] != -1){
			cout << parent[i] << " - " << i << " : " << adj[i][parent[i]] << endl;
			totalWeight += adj[i][parent[i]];
		}	
	}
	cout << "Total MST weight = " << totalWeight << endl;
}

//KRUSKAL'S SHENANIGANS

int find(int x, int parent[]){
	if(parent[x] == x) return x;  //if the parent and x are the same, return this guy
	return find(parent[x], parent);  //if they aren't, keep askign the parent until you get the main guy
}

void unionSets(int u, int v, int parent[]){
	int rootU = find(u, parent);  //find u's boss
	int rootV = find(v, parent);  //find v's boss
	
	if(rootU != rootV) parent[rootV] = rootU;  //if u's boss and v's boss aren't they same, they can be included in the same set and be connected
}

//these two functions above are for cycle detection

void kruskals(){
	Edge edges[20];
	int edgeCount = 0;
	
	for(int i=0; i<MAX; i++){
		for(int j=i+1; j<MAX; j++){  //since undirected graph, we start at i+1 to avoid counting the same edge twice
			if(adj[i][j] != 0){
				edges[edgeCount].u = i;
				edges[edgeCount].v = j;
				edges[edgeCount].w = adj[i][j];
				edgeCount++;
			}
		}
	}
	//sort edges in from smallest to biggest
	for(int i=0; i<edgeCount; i++){
		for(int j=0; j<edgeCount-i-1; j++){
			if(edges[j].w > edges[j+1].w){
				Edge temp = edges[j];
				edges[j] = edges[j+1];
				edges[j+1] = temp;
			}
		}
	}
	
	int parent[MAX];
	for(int i=0; i<MAX; i++) parent[i] = i;
	int totalWeight = 0, selectedEdges = 0;
	
	for(int i=0; i<edgeCount; i++){
		int u = edges[i].u;
		int v = edges[i].v;
		int w = edges[i].w;
		int rootU = find(u, parent);
		int rootV = find(v, parent);
		
		if(rootU != rootV){  //only allow connection when these guys differ
			cout << u << " - " << v << " : " << w << endl;
			unionSets(u, v, parent);
			totalWeight += w;
			selectedEdges++;
			
			if(selectedEdges == MAX-1) break;
		}
	}
	cout << "Total weight = " << totalWeight << endl;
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

int main(){
	//MIN SPANNING TREE WITH V VERTICES WILL HAVE EXACTLY V-1 EDGES!!!!
	
	addWEdge(0, 1, 4);  //A-B
	addWEdge(1, 2, 3);  //B-C
	addWEdge(2, 3, 2);  //C-D
	addWEdge(3, 4, 6);  //D-E
	addWEdge(4, 5, 5);  //E-F
	addWEdge(5, 0, 9);  //F-A
	addWEdge(0, 3, 7);  //A-D
	addWEdge(1, 4, 4);  //B-E
	
	dispArr();
	prims();
	kruskals();
	
	return 0;
}