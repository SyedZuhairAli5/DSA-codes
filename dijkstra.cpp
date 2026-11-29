#include <iostream>
using namespace std;

const int INF = 9999;  //for dijkstra
const int MAX = 5;
int adj[MAX][MAX] = {0};

void addWEdge(int u, int v, int w){
	adj[u][v] = w;
	adj[v][u] = w;
}

void dijkstra(int source){
	int dist[MAX] = {0};
	bool visited[MAX] = {false};	
	for(int i=1; i<MAX; i++){
		dist[i] = INF;
		visited[i] = false;
	}
	
	dist[source] = 0; //from where we start, be it 0, 1, 2, etc
	
	for(int i=0; i<MAX; i++){
		int minDistance = INF;
		int current = -1;  //current node: 0, 1, 2... that has the distance
		
		//find the closest unvisited vertex
		for(int j=0; j<MAX; j++){
			if(!visited[j] && dist[j] < minDistance){  //check if this node J is unvisited and has a smaller distance than minDistance
				minDistance = dist[j];
				current = j;
			}
		}	
		
		if(current == -1) break;
		visited[current] = true;
		//the dijkstra route adding thingy from discrete: check neighbours
		for(int j=0; j<MAX; j++){
			if(adj[current][j] != 0 && !visited[j]){
				int newDistance = dist[current] + adj[current][j];
				
				if(newDistance < dist[j]) dist[j] = newDistance;
			}
		}
	}
	
	cout << "Shortest distances from vertex 0 to every other vertex:\n";
    for(int i = 0; i < MAX; i++){
        cout << "Vertex " << i << ": ";
        if(dist[i] == INF) cout << "Unreachable";
        else cout << dist[i];
        cout << endl;
    }
	
}

void dispAdjMatrix(){
	for(int i=0; i<MAX; i++){
		for(int j=0; j<MAX; j++){
			cout << adj[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
}

int main(){
	addWEdge(0, 1, 4);
	addWEdge(1, 2, 2);
	addWEdge(2, 3, 3);
	addWEdge(3, 4, 2);
	addWEdge(4, 0, 3);
	addWEdge(1, 3, 6);
	addWEdge(1, 4, 5);
	
	dispAdjMatrix();
	dijkstra(0);
	
	return 0;
}