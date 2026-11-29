#include <iostream>
#include <cmath>

using namespace std;
void displayArr(int arr[], int size){
	for(int i=0; i<size; i++){cout << arr[i] << " ";}
	cout << endl;
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
    	bool swapped = false;
    	
        for (int j = 0; j < size - i - 1; j++) {
            // Compare adjacent elements and swap if they are in the wrong order
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        		
		if(swapped == false){break;}
    }
}

void insertionArmSorter(int arr[], int size){
	int *shifts = new int[size];
	for(int i=0; i<size; i++){shifts[i] = 0;}
	for (int i = 1; i < size; i++) {
	 		
	        int key = arr[i];
	        int j = i - 1;
	        while (j >= 0 && arr[j] > key){
	            arr[j + 1] = arr[j];
	            j--;
	            shifts[i]++;
	        }
	        
	        arr[j + 1] = key;
	        cout << "Current array state: ";
	        displayArr(arr, size);
	        cout << "Shifts: " << shifts[i] << endl;
			if(shifts[i] == 0){cout << "No shifts required" << endl;}
	}
	
	int totalShifts = 0;
	for(int i=0; i<size; i++){totalShifts += shifts[i];}
	cout << "Total shifts = " << totalShifts << endl;
}	

int midpointSplitSearch(int arr[], int size, int targetID){
	for(int i=0; i<size-1; i++){
		if(arr[i] > arr[i+1]){
			cout << "Array not sorted" << endl;
			return -1;
		}
	}
	
	int low = 0;
	int high = size-1;
	int steps = 0;
	
	while(low <= high){
		steps++;
		int mid = low+(high-low)/2;
		
		cout << "Low = " << low << endl << "High = " << high << endl << "Mid = " << mid << endl;
		float searchSpace = ((static_cast<float>(high)-low+1)/size)*100;
		cout << "Search space = " << searchSpace << "%" << endl;
		if(targetID == arr[mid]){
			cout << targetID << " found at: " << mid << endl;
			cout << "Steps taken = " << steps << endl;
			cout << "Theoretical max steps = " << floor(log2(size))+1 << endl;
			return mid;	
		}
		if(targetID < arr[mid]){
			high = mid-1;
		}
		else{
			low = mid+1;
		}
	}
	cout << "Not found :(" << endl;
	return -1;
}

int main() {
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr)/sizeof(arr[0]);
	
	displayArr(arr, n);
	bubbleSort(arr, n);
	displayArr(arr, n);
	midpointSplitSearch(arr, n, 25);
	
    return 0;
}
