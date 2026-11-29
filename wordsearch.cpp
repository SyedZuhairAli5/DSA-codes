#include <iostream>
#include <string>
using namespace std;

char board[3][4] = {{'A', 'B', 'C', 'E'},
					{'S', 'F', 'C', 'S'},
					{'A', 'D', 'E', 'E'}};
int solMatrix[3][4] = {0};
string word = "ABCCED";

bool search(int row, int col, int wordIndex){
	if(row < 0 || col < 0 || row >= 3 || col >= 4)return false;
	if(board[row][col] != word[wordIndex])return false;
	if(wordIndex == word.length() - 1){
		solMatrix[row][col] = 1;
		return true;		
	} 
	
	char ogChar = board[row][col];
	board[row][col] = '#';
	
	bool charFound = search(row+1, col, wordIndex+1) || //down
					 search(row-1, col, wordIndex+1) || //up
					 search(row, col+1, wordIndex+1) || //right
					 search(row, col-1, wordIndex+1); //left
	
	if(charFound){
		solMatrix[row][col] = 1;
	}
	board[row][col] = ogChar;
	return charFound;	
}

bool exist(){
	for(int i=0; i<3; i++){
		for(int j=0; j<4; j++){
			if(search(i, j, 0))return true;
		}
	}
	return false;
}

int main(){
	
	if(exist()){
		cout << "Word exists!" << endl << "Path taken:" << endl << endl;
		
		//shows the final path of the solution
		for(int i=0; i<3; i++){
			for(int j=0; j<4; j++){
				cout << solMatrix[i][j] << " ";
			}
			cout << endl;
		}
	}
	else{cout << "Word does not exist..." << endl;}
	
	return 0;
}