#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Habit{
    string name;
    string description;
    int ID;
    bool isActive;
    string creationDate;
};

void addHabit(vector<Habit>& habits, int& nextID){
    Habit h1;
    cout<<"Enter the habit's name: ";
    getline(cin, h1.name);
    cout<<"Enter its description: ";
    getline(cin, h1.description);
    cout<<"Habit saved successfully"<<endl;
    h1.ID = nextID;
    nextID++;
    h1.isActive=true;
    habits.push_back(h1);
}

void viewHabits(const vector<Habit>& habits){
    if(habits.empty()){
        cout<<"No habits recorded"<<endl;
    }
    else{
        for(const Habit& h: habits){
            cout<<"Habit's ID: "<<h.ID<<endl;
            cout<<"Habit's name: "<<h.name<<endl;
            cout<<"Habit's description: "<<h.description<<endl;
            if(h.isActive){
                cout<<"Habit is active"<<endl;
            }
            else{
                cout<<"Habit is archived"<<endl;
            }
            cout<<endl;
        }
    }
}

void editHabit(vector<Habit>& habits){
    cout<<"Enter the ID of the habit you want to edit: ";
    int editID;
    cin>>editID;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    bool check=false;
    for(Habit& h: habits){
        if(h.ID == editID && h.isActive==true){
            cout<<"Enter the new habit name: ";
            getline(cin, h.name);
            cout<<"Enter the new description: ";
            getline(cin, h.description);
            check=true;
            cout<<"Habit updated successfully!"<<endl;
            break;
        }
        if(h.ID == editID && h.isActive==false){
            cout<<"Habit is archived and hence not editable "<<endl;
            check=true;
            break;
        }
    }
    if(check==false){
        cout<<"ID does not exist"<<endl;
    }
}

void Welcome(){
    cout<<"=================CONSTELLA================"<<endl;
    cout<<"Welcome to Constella- The Habit Tracker where you can easily track your daily habits, create schedules, stay consistent and much more."<<endl;
}

int main(){
    Welcome();
    vector<Habit> habits;
    int nextID=1;
    int choice;

    do{
        cout<<"Choice 1: Add a new habit"<<endl<<"Choice 2: View habits"<<endl<<"Choice 3: Edit habit"<<endl<<"Choice 4: Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:{
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                addHabit(habits, nextID);
                break;
            }
            case 2:{
                viewHabits(habits);
                break;
            }
            case 3:{
                editHabit(habits);
                break;
            }
            case 4:{
                cout<<"Exiting"<<endl;
                break;
            }
            default:{
                cout<<"Invalid Choice"<<endl;
            }
        }
    }

    while(choice!=4);
}