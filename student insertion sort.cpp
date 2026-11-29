#include <iostream>

using namespace std;

class Student{
	private:
		string rollNo;
		string name;
		int marks;
	
	public:
		Student(string rn, string n, int m): rollNo(rn), name(n), marks(m){}
		
		void dispInfo(){
			cout << "--------------------------------" << endl;
			cout << "Student Roll Number: " << rollNo << endl;
			cout << "Student Name: " << name << endl;
			cout << "Student Marks: " << marks << endl;
			cout << "--------------------------------" << endl;
		}
		
	bool operator<(const Student& stud){
		if(marks < stud.marks){return true;}
		else{return false;}
	}
	
	Student operator=(const Student& stud){
		if(this == &stud){
			return *this;
		}
		
		rollNo = stud.rollNo;
		name = stud.name;
		marks = stud.marks;
		return *this;
	}	
};

void insertionSortStudents(Student s[], int size){
	cout << "Original Array: \n";
    for (int i = 0; i < size; i++) {
        s[i].dispInfo();
    }
    cout << endl;
    
    //insertion sorting
    for(int i=1; i<size; i++){
    	Student sKey = s[i];
    	int j = i-1;
    	
    	while(j>=0 && s[j] < sKey){
    		s[j+1] = s[j];
    		j--;
		}
		
		s[j+1] = sKey;
    	
	}
	
	cout << endl << "Sorted Array: \n";
	for (int i = 0; i < size; i++) {
        s[i].dispInfo();
    }
    cout << endl;
    
}

int main(){
	Student studs[] = {Student("25K001", "John", 72), Student("25K002", "Jane", 82), Student("25K003", "James", 64), Student("25K004", "Jean", 85), Student("25K005", "Jimmy", 57)};
	int classSize = sizeof(studs)/sizeof(studs[0]);
	insertionSortStudents(studs, classSize);
	
	return 0;
}