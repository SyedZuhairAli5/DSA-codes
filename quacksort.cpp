#include <iostream>
using namespace std;

void dispArr(int arr[], int size){
	for(int  i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

int partition(int arr[], int low, int high){
	int pivot = arr[high]; //use the last element as the pivot (example)
	int i = low-1;
	
	for(int j = low; j<high; j++){
		if(arr[j] <= pivot){
			i++;
			swap(arr[i], arr[j]);
		}
	}
	//place the pivot in its correct position
	swap(arr[i+1], arr[high]);
	return i+1;
}

void quackSort(int arr[], int low, int high){
	if(low < high){
		int pivotIndex = partition(arr, low, high);
		quackSort(arr, low, pivotIndex-1);
		quackSort(arr, pivotIndex+1, high);
	}
}

int main(){
	int arr[] = {43, 25, 12, 9, 18, 31, 38, 20};
	int size = sizeof(arr)/sizeof(arr[0]);
	dispArr(arr, size);
	quackSort(arr, 0, size-1);
	dispArr(arr, size);
	
	return 0;
}