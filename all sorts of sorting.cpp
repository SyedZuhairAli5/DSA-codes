#include <iostream>
using namespace std;

void display(int arr[], int size){
	cout << "Array elements: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

void bubbleSort(int arr[], int size){
	bool swapped = true;
	
	for(int i=0; i<size-1; i++){
		swapped = false;
		
		for(int j=0; j<size-i-1; j++){
			if(arr[j] > arr[j+1]){
				swap(arr[j], arr[j+1]);
				swapped = true;
			}
		}
		if(!swapped){break;}
	}
	
	display(arr, size);
}

void insertionSort(int arr[], int size){
	for(int i=1; i<size; i++){
		int key = arr[i];
		int j = i-1;
		
		while(j>=0 && arr[j] > key){
			arr[j+1] = arr[j];
			j--;
		}
		arr[j+1] = key;  //we can't access arr[-1] so of course we have to do arr[j+1] here
	}
	
	display(arr, size);
}

void selectionSort(int arr[], int size){
	for(int i=0; i<size-1; i++){
		int minIndex = i;
		
		for(int j=i+1; j<size; j++){
			if(arr[j] < arr[minIndex]){
				minIndex = j;
			}
		}
		swap(arr[i], arr[minIndex]);
	}
	
	display(arr, size);
}

void shellSort(int arr[], int size){
	for(int gap = size/2; gap>0; gap/=2){
		for(int i=gap; i<size; i++){   //didn't do the i+gap thing here because we check BEHIND in insertion sort, not AHEAD like bubble sort
			int key = arr[i];
			int j = i;
			
			while(j>=0 && arr[j-gap] > key){   //arr[j] > key shabang is happening here
				arr[j] = arr[j-gap];     //arr[j+1] = arr[j] shabang is happening here
				j-=gap;
			}	
			
			arr[j] = key;    //arr[j+1] = key shabang here
		}
	}
	
	display(arr, size);
}

void combSort(int arr[], int size){
	int gap = size;
	bool swapped = true;
	
	while(gap > 1 || swapped == true){
		gap /= 1.3;
		if(gap < 1)gap = 1;
		swapped = false;
		
		for(int i=0; i+gap<size; i++){
			if(arr[i] > arr[i+gap]){
				swap(arr[i], arr[i+gap]);
				swapped = true;
			}
		}
	}
}

int binarySearch(int target, int arr[], int size){
	int left = 0;
	int right = size-1;
	
	while(left <= right){
		int mid = (left+right)/2;  //avg of left and right; (0+8)/2
		
		if(target == arr[mid]){
			cout << target << " found at index ";
			return mid;
		}
		if(target > arr[mid]){
			left = mid+1;
		}
		else if(target > arr[mid]){
			right = mid-1;
		}
	}
	cout << "Not found ";
	return -1;
}

int main(){
		
	int arr[] = {11,41,24,16,17,44,3,12,7};
	int size = sizeof(arr)/sizeof(arr[0]);
	
	display(arr, size);
	combSort(arr, size);
	cout << binarySearch(41, arr, size);
	
	return 0;
}