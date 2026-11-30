#include <iostream>
using namespace std;

const int SIZE = 11;
const int R = 7;

int hashFunc1(int key){return key%SIZE;}
int hashFunc2(int key){return R - (key%R);}

int hashTable[SIZE] = {0};
bool occupied[SIZE] = {false};

void insertDouble(int key){
	int index = hashFunc1(key);
	int step = hashFunc2(key);
	
	for(int i=0; i<SIZE; i++){
		int newIndex = (index + i*step)%SIZE;
		
		if(!occupied[newIndex]){
			hashTable[newIndex] = key;
			occupied[newIndex] = true;
			cout << key << " inserted at " << newIndex << endl;
			return;
		}
		
	}
	cout << "Hash table full" << endl;
}

bool searchDouble(int sKey){
	int index = hashFunc1(sKey);
	int step = hashFunc2(sKey);
	
	for(int i=0; i<SIZE; i++){
		int newIndex = (index + i*step)%SIZE;
		
		if(!occupied[newIndex]) return false;
		if(hashTable[newIndex] == sKey) return true;
	}
	
	return false;
}

int main(){
	int ids[] = {23, 33, 43, 53};
	int size = sizeof(ids)/sizeof(ids[0]);
	
	for(int i=0; i<size; i++){
		insertDouble(ids[i]);
	}
	
	cout << searchDouble(23) << endl;
	
	return 0;
}