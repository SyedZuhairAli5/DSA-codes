
#include <iostream>
using namespace std;

void dispArr(int arr[], int size){
    for(int i=0; i<size; i++){
        cout << arr[i] << " ";
    }
    cout << endl;
}

class Heap{
    int arr[50];
    int size;

    public:
        Heap(): size(0){
            for(int i=0; i<50; i++) arr[i] = -1;
        }

        void maxHeapify(int i){
            int largest = i;
            int left = 2*i + 1;
            int right = 2*i + 2;

            if(left < size && arr[left] > arr[largest])largest = left;
            if(right < size && arr[right] > arr[largest])largest = right;
            if(largest != i){
                swap(arr[i], arr[largest]);
                maxHeapify(largest);
            }
        }

        void buildMaxHeap(){
            for(int i=(size/2)-1; i>=0; i--){
                maxHeapify(i);
            }
        }

        void insert(int val){
            if(size == 50) return;

            int i = size;
            arr[size++] = val;

            while(i > 0){
                int parent = (i-1)/2;
                if(arr[parent] >= arr[i])
                    break;
                swap(arr[parent], arr[i]);
                i = parent;
            }
        }
		
		void deletion(){
			if(size == 0)return;
			arr[0] = arr[--size];
			maxHeapify(0);
		}
		
        void disp(){
            dispArr(arr, size);
        }
};

int main(){
	int arr[] = {50, 30, 40, 10, 60};
	int size = sizeof(arr)/sizeof(arr[0]);
    Heap h;
    
    for(int i=0; i<size; i++){
    	h.insert(arr[i]);
	}
    
    h.disp();
    h.deletion();
    h.disp();

    return 0;
}