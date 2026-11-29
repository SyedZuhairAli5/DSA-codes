#include <iostream>
using namespace std;

void displayArr(int arr[], int size){
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

void selectionSort(int arr[], int size){
	int actualSwaps = 0;
	int skippedSwaps = 0;
	int totalComps = 0;
	
	cout << "Original array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl << endl;
	
	for(int i=0; i<size-1; i++){
		int minValueIndex = i; //assume arr[i] is the smallest value
		cout << "Pass " << i+1 << ":\n";
		for(int j=i+1; j<size; j++){ //checks the entire array from i for the smallest value
			totalComps++;
			if(arr[j] < arr[minValueIndex]){
				minValueIndex = j;
			}
		}
		
		if(minValueIndex != i){
			cout << "Swapped " << arr[i] << " with " << arr[minValueIndex] << endl; 
			swap(arr[i], arr[minValueIndex]);	
			actualSwaps++;		
		}
		else{
			cout << "No swap performed this pass" << endl;
			skippedSwaps++;
		}


		for(int k=0; k<size; k++){
			cout << arr[k] << " ";
		}
		cout << endl << endl;
	}
	
	cout << "Sorted array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
	cout << "Actual swaps = " << actualSwaps << endl;
	cout << "Skipped swaps = " << skippedSwaps << endl;
	cout << "Total comparisons = " << totalComps << endl;
	float ratio = (static_cast<float>(actualSwaps)/totalComps)*100;
	cout << "Swap:Comparison ratio = " << ratio << endl;
}

void shellSort(int arr[], int size){ //insertion sort, but now with gaps
	cout << "Original array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl << endl;
	
	for(int gap = size; gap > 0; gap/=2){ //this loop is responsible for decreasing the gap each run
		
		for(int i = gap; i<size; i++){ //this is where the insertion sort logic happens
			int key = arr[i];
			int j = i;
			while(j >= gap && arr[j-gap] > key){
				arr[j] = arr[j-gap];
				j -= gap;
			}			
			
			arr[j] = key;
		}
	}
	
	cout << "Sorted array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;	
}

void combSort(int arr[], int size){ //bubble sort, but now with gaps
	cout << "Original array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl << endl;
	
	int gap = size;
	bool swapped = true;
	
	while(gap > 1 || swapped == true){
		gap /= 1.3;
		if(gap <1){gap = 1;}
		swapped = false;
		
		for(int i=0; i+gap < size; i++){
			if(arr[i] > arr[i+gap]){
				swap(arr[i], arr[i+gap]);
				swapped = true;
			}
		}
	}
	
	cout << "Sorted array: ";
	for(int i=0; i<size; i++){
		cout << arr[i] << " ";
	}
	cout << endl;	
}

void diminishingDistanceScanner(int arr[], int size){
    for(int gap = size / 2; gap >= 1; gap /= 2){
        int phaseComparisons = 0, phaseSwaps = 0;

        cout << "Current gap = " << gap << endl;
        float percentage = (static_cast<float>(gap) / size) * 100;
        cout << "Gap percentage = " << percentage << "%" << endl;

        for(int i = gap; i < size; i++){
            int temp = arr[i];
            int j = i;

            while(j >= gap){
                phaseComparisons++;
                if(arr[j - gap] > temp){
                    arr[j] = arr[j - gap];
                    j -= gap;
                    phaseSwaps++;
                }
                else{break;}
            }
            arr[j] = temp;
        }
        
        cout << "Comparisons = " << phaseComparisons << endl;
        cout << "Swaps = " << phaseSwaps << endl;
        cout << "Array: ";
        for(int i = 0; i < size; i++){cout << arr[i] << " ";}

        cout << endl;
    }
}

int main(){
	int arr[] = {64, 25, 12, 22, 11};
	int size = sizeof(arr)/sizeof(arr[0]);

	cout << "---------SHELL SORT---------\n";
	diminishingDistanceScanner(arr, size);
	return 0;
}