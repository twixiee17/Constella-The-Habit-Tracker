#include <iostream>
#include <vector>
#include <string>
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
    cout<<"Enter the habit's name"<<endl;
    getline(cin, h1.name);
    cout<<"Enter its description"<<endl;
    getline(cin, h1.description);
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

void Welcome(){
    cout<<"CONSTELLA"<<endl;
    cout<<"Welcome to Constella- The Habit Tracker where you can easily track your daily habits, create schedules, stay consistent and much more."<<endl;
}

int main(){
    Welcome();
    vector<Habit> habits;
    int nextID=1;
    addHabit(habits, nextID);
    addHabit(habits, nextID);
    viewHabits(habits);
}