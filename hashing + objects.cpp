#include <iostream>
using namespace std;

const int SIZE = 7;
bool occupied[SIZE] = {false};

class Student{
	public:
		int rollNum;
		string name;
		
		Student(int r=0, string n=" "): rollNum(r), name(n){}
		void disp(){
			cout << "Name: " << name << endl;
			cout << "Roll Number: " << rollNum << endl;
			cout << "--------------------" << endl; 
		}		
};

Student hashTable[SIZE];

int studHash(Student s){return s.rollNum%SIZE;}

void insert(Student s){
	int index = studHash(s);
	
	for(int i=0; i<SIZE; i++){
		int newIndex = (index + i)%SIZE;
		if(!occupied[newIndex]){
			hashTable[newIndex] = s;
			occupied[newIndex] = true;
			cout << s.name << " inserted at " << newIndex << endl;
			return;
		}
	}
	cout << "Hash table full" << endl;
}

int main(){
	Student stud[] = {Student(574, "John"), Student(785, "Jim"), Student(828, "Jean"), Student(825, "Jane")};
	int size = sizeof(stud)/sizeof(stud[0]);
	
	for(int i=0; i<size; i++){
		insert(stud[i]);
	}
	
	cout << "\n----HASH TABLE CONTENTS----\n";
	for(int i=0; i<size; i++){
		stud[i].disp();
	}
	
	return 0;
}