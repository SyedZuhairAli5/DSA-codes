
#include <iostream>
using namespace std;

int hashFunc(int key, int size) {return key % size;}

void insertInto(int table[], bool occupied[], int key, int size){
    int index = hashFunc(key, size);

    for(int i = 0; i < size; i++) {
        int newIndex = (index + i) % size;

        if(!occupied[newIndex]) {
            table[newIndex] = key;
            occupied[newIndex] = true;
            return;
        }
    }
}

void rehash(int* &table, bool* &occupied, int &size){
    int oldSize = size;
    size = size * 2;
    int* newTable = new int[size]();  //dma and initialize at the same time
    bool* newOccupied = new bool[size]();
    
    for(int i = 0; i < oldSize; i++){
        if(occupied[i]){insertInto(newTable, newOccupied, table[i], size);}  //recalculate the position of the elements in the prev hash table
    }

    delete[] table;
    delete[] occupied;
    table = newTable;
    occupied = newOccupied;

    cout << "Rehashed! New size: " << size << endl;
}

int main() {
    int size = 10;
    int count = 0;
    int* hashTable = new int[size]();
    bool* occupied = new bool[size]();
    int ids[] = {23, 47, 62, 35, 24, 33, 10, 20};

    for(int i = 0; i < 8; i++) {
        if((double)(count + 1) / size > 0.7){  // Check load factor before insertion
            rehash(hashTable, occupied, size);
        }

        insertInto(hashTable, occupied, ids[i], size);
        count++;
    }
    cout << "\nFinal Hash Table:\n";

    for(int i = 0; i < size; i++) {
        if(occupied[i]) cout << i << " -> " << hashTable[i] << endl;
    }

    delete[] hashTable;
    delete[] occupied;
    return 0;
}