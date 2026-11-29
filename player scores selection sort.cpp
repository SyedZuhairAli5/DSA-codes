#include <iostream>
using namespace std;

void selectionSortScores(int arr[], int size){
	for(int i=0; i<size; i++){
		int maxIndex = i;
		for(int j=i+1; j<size; j++){
			if(arr[j] > arr[maxIndex]){maxIndex = j;}
		}
		
		swap(arr[i], arr[maxIndex]);
	}	
}

int main(){
	int pScores[3][5] = {{31,12,54,25,46}, {14,21,33,76,92}, {65,27,42,24,55}}; 
	int roundSize = sizeof(pScores[0])/sizeof(pScores[0][0]);
	
	cout << "--------PLAYER SCORES BEFORE SORTING--------" << endl;
	for(int i=0; i<3; i++){
		cout << "PLAYER " << i+1 << "=> ";
		for(int j=0; j<5; j++){
			cout << pScores[i][j] << ", ";
		}
		cout << endl;
		selectionSortScores(pScores[i], roundSize);
	}
	
	cout << "\n--------PLAYER SCORES AFTER SORTING--------" << endl;
	for(int i=0; i<3; i++){
		cout << "PLAYER " << i+1 << "=> ";
		for(int j=0; j<5; j++){
			cout << pScores[i][j] << ", ";
		}
		cout << endl;
	}
	
	return 0;
}