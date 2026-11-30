#include <iostream>
using namespace std;

const int SIZE = 10;

int hashFunc(int key){return key%SIZE;}

int hashTable[SIZE] = {0};
bool occupied[SIZE] = {false};

void insertLinear(int key){
	int index = hashFunc(key);
	
	for(int i=0; i<SIZE; i++){
		int newIndex = (index + i)%SIZE;
		if(!occupied[newIndex]){
			hashTable[newIndex] = key;
			occupied[newIndex] = true;
			
			cout << key << " inserted at " << newIndex << endl;
			return;
		}
	}
	cout << "Hash table full" << endl;
}

bool searchLinear(int sKey){
	int index = hashFunc(sKey);
	
	for(int i=0; i<SIZE; i++){
		int newIndex = (index + i)%SIZE;
		
		if(!occupied[newIndex]) return false;
		if(hashTable[newIndex] == sKey) return true;
	}
	return false;
}

int main(){
	int ids[] = {23, 33, 43, 53};
	int size = sizeof(ids)/sizeof(ids[0]);
	
	for(int i=0; i<size; i++){insertLinear(ids[i]);}
	
	cout << searchLinear(33) << endl;
	
	return 0;
}