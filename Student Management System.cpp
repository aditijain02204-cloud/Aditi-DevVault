#include <iostream>
#include <string>
#include <limits>
#include<fstream> 
using namespace std;
struct Student{
		string name;
	int rollno;
	float marks;
	string department;
	};
	void saveToFile(Student student[], int studentCount){
		ofstream
		file("C:\\Users\\aditi\\Documents\\students.txt");
		for(int i=0; i<studentCount; i++){
			file<<student[i].name<<endl;
			file<<student[i].rollno<<endl;
			file<<student[i].marks<<endl;
			file<<student[i].department<<endl;
		}
		file.close();
	}
	void loadFormFile(Student student[],int &studentCount){
		ifstream
		file("C:\\Users\\aditi\\Documents\\students.txt");
		if(!file){
			return;
		}
		while(studentCount<100&&getline(file,student[studentCount].name)){
			if(!(file>>student[studentCount].rollno))
			break;
			if(!(file>>student[studentCount].marks))
			break;
			file.ignore(numeric_limits<streamsize>::max(),'\n');
			if(!getline(file,student[studentCount].department))
			break;
			studentCount++;
			cout<<"Record loaded: "<<student[studentCount-1].name<<endl;
		}
		file.close();
	}
int main(){
	Student student[100];
	int studentCount=0;
	 int choice;
	 loadFormFile(student,studentCount);
	 while(true){
	 	cout<<"\n=================================";
	 	cout<<"\n  STUDENT MANAGMENT SYSTEM ";
	 	cout<<"\n=================================";
	 	cout<<"\n1.Add Student";
	 	cout<<"\n2.Display";
	 	cout<<"\n3.Search";
	 	cout<<"\n4.Update Student";
	 	cout<<"\n5.Delete Student";
	 	cout<<"\n6.Exit";
		cout<<"\nEnter your choice: ";
	 	cin>>choice;
	 	switch(choice){
		 case 1:
		 	if(studentCount<100){
		 	cin.ignore(numeric_limits<streamsize>::max(),'\n');
	cout<<"Enter Student name: ";
       getline(cin,student[studentCount].name);
	cout<<"enter Roll number: ";
	cin>>student[studentCount].rollno;
	cout<<"Enter Marks: ";
	cin>>student[studentCount].marks;
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
	cout<<"Enter deparment name: ";
	getline(cin,student[studentCount].department);
	
	studentCount++;
	saveToFile(student,studentCount);
	cout<<"\nSTUDENT ADDED SUCCESSFULLY!";
}
else{
	cout<<"\nSTUDENT STORAGE IS FULL!";
}
	break;
	
	case 2:
		if(studentCount>0){
			for(int i=0; i<studentCount; i++){
		
	cout<<"\n------STUDENT DETAILS------"<<endl;
	cout<<"NAME: "<<student[i].name<<endl;
	cout<<"ROLL NUMBER: "<<student[i].rollno<<endl;
	cout<<"MARKS: "<<student[i].marks<<endl;
	cout<<"DEPARTMENT NAME: "<<student[i].department<<endl;
}
}
else{
	cout<<"\nNO STUDENT RECORD FOUND!";
}
	break;
	case 3:
		if(studentCount>0){
			int searchRoll;
			bool found=false;
			cout<<"\nEnter Roll Number to serach: ";
			cin>>searchRoll;
			for(int i=0; i<studentCount; i++){
				if(student[i].rollno==searchRoll){
				
				cout<<"\nStudent Found!"<<endl;
				cout<<"Name: "<<student[i].name<<endl;
				cout<<"Roll Number: "<<student[i].rollno<<endl;
				cout<<"Marks: "<<student[i].marks<<endl;
				cout<<"Department: "<<student[i].department<<endl;
				  found = true;
				break;
			}
			}
			if(found == false){
					cout<<"\nSTUDENT IS NOT FOUND!";
			}
		}
			else{
				cout<<"\nNO STUDENT RECORD AVAILABLE!";
		}
		break;
		case 4:
			if(studentCount>0){
				int searchRoll;
				bool found = false;
				cout<<"\nEnter roll number to Update: ";
				cin>>searchRoll;
				for(int i=0; i<studentCount; i++){
					if(student[i].rollno==searchRoll){
						cout<<"\nEnter New Name: ";
						cin.ignore(numeric_limits<streamsize>::max(),'\n');
						getline(cin,student[i].name);
						cout<<"Enter New Marks: ";
						cin>>student[i].marks;
						cout<<"Enter New Department: ";
						cin.ignore(numeric_limits<streamsize>::max(),'\n');
						getline(cin,student[i].department);
						found = true;
						cout<<"\nSTUDENT UPDATEDED SUCCESSFULLY!";
						saveToFile(student,studentCount);
						break;
					}
				}
				if(found==false){
					cout<<"\nSTUDENT NOT FOUND!";
				}
			}
			else{
				cout<<"\nNO STUDENT RECORD AVALIABLE!";
			}
			break;
			case 5:
				if(studentCount>0){
					int deleteRoll;
					bool found = false;
					cout<<"\nEnter Roll Number To Delete: ";
					cin>>deleteRoll;
					for(int i=0; i<studentCount; i++){
						if(student[i].rollno==deleteRoll){
							for(int j=i; j<studentCount-1; j++){
								student[j] = student[j+1];
							}
							studentCount--;
							saveToFile(student,studentCount);
							found = true;
							cout<<"\nSTUDENT DELETED SUCCESSFULLY!";
							break;
						}
					}
					if(found == false){
						cout<<"\nSTUDENT NOT FOUND!";
					}
				}
				else{
					cout<<"\nNO STUDENT RECORD AVALIABLE!";
				}
				break;
		case 6:
			cout<<"\nTHANK YOU!";
	return 0;
	default: 
	cout<<"\nINVALID CHOICE TRY AGAIN.";
}
}
return 0;
}
