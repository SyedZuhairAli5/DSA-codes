#include <iostream>
using namespace std;

class Student{
	string name;
	int age, rollNum;
	
	public:
		Student(): name(" "), age(0), rollNum(0){}
		Student(string n, int a, int r): name(n), age(a), rollNum(r){}
		
		void dispStud(){
			cout << "-------------------------------" << endl;
			cout << "Student name: " << name << endl;
			cout << "Age: " << age << endl;
			cout << "Roll Number: " << rollNum << endl;
			cout << "-------------------------------" << endl << endl;
		}
		
		bool operator<=(const Student& other) const{
			return age <= other.age;
		}
};

void dispArr(Student arr[], int size){
	for(int i=0; i<size; i++){
		arr[i].dispStud();
	}
	cout << endl;
}

void mergeArr(Student arr[], Student temp[], int left, int mid, int right){
	int i = left;
	int j = mid+1;
	int k = left;  //tracks where to place the next element in temp
	
	//comp elements from both halves 
	while(i <= mid && j <=right){
		if(arr[i] <= arr[j]){
			temp[k] = arr[i];
			i++;
		}
		else{
			temp[k] = arr[j];
			j++;
		}
		k++;
	}
	
	while(i <= mid){  //copy left elements once right elements are done
		temp[k] = arr[i];
		i++;
		k++;
	} 
	
	while(j <= right){
		temp[k] = arr[j];
		j++;
		k++;
	}
	
	//copy back into the og array
	for(int x = left; x <= right; x++){
		arr[x] = temp[x];
	}
}

void mergeSort(Student arr[], Student temp[], int left, int right){
	if(left >= right)return;
	
	int mid = left + (right-left)/2;  //another way of writing (right+left)/2
	mergeSort(arr, temp, left, mid); //sort the left half
	mergeSort(arr, temp, mid+1, right); //sort the right half
	mergeArr(arr,temp, left, mid, right);
}

int main(){
	Student studArr[] = {Student("John", 19, 1), Student("Jane", 23, 2), Student("James", 15, 3), Student("Jean", 37, 4), Student("Jimmy", 14, 5)};
	int arr[] = {43, 25, 12, 27, 18, 31, 38, 9};
	int size = sizeof(studArr)/sizeof(studArr[0]);
	Student temp[size];
	
	cout << "Before sorting: " << endl;
	dispArr(studArr, size);
	cout << "After sorting: " << endl;
	mergeSort(studArr, temp, 0, size-1);
	dispArr(studArr, size);
	
	return 0;
}