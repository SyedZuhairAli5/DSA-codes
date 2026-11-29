#include <iostream>
using namespace std;

void dispArr(int arr[], int size){
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

void countingSort(int arr[], int size) {
    int max = arr[0];

    for (int i = 1; i < size; i++) {
        if (arr[i] > max)max = arr[i];
    }

    int* count = new int[max + 1]();  //() initializes all elements to 0

    for (int i = 0; i < size; i++) {
        count[arr[i]]++;
    }

    int index = 0;

    for (int i = 0; i <= max; i++) {
        while (count[i] > 0) {
            arr[index++] = i;
            count[i]--;
        }
    }

    delete[] count;
}

int main(){
	int arr[] = {4, 2, 2, 8, 3, 3, 1};
	int size = sizeof(arr)/sizeof(arr[0]);
	dispArr(arr, size);
	countingSort(arr, size);
	dispArr(arr, size);
	
	return 0;
}