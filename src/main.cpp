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
        int choice;
        cout<<"Select your choice: "<<endl<<"Choice 1: View active habits"<<endl<<"Choice 2: View archived habits"<<endl<<"Choice 3: View all habits"<<endl;
        cin>>choice;
        bool check=false;
        if(choice ==1){
            for(const Habit& h: habits){
                if(h.isActive){
                    cout<<"Habit's ID: "<<h.ID<<endl;
                    cout<<"Habit's name: "<<h.name<<endl;
                    cout<<"Habit's description: "<<h.description<<endl;
                    cout<<"Habit is active"<<endl;
                    cout<<endl;
                    check=true;
                }
            }
            if(!check){
                cout<<"No active habits"<<endl;
            }
        }
        else if(choice == 2){
            for(const Habit& h: habits){
                if(!h.isActive){
                    cout<<"Habit's ID: "<<h.ID<<endl;
                    cout<<"Habit's name: "<<h.name<<endl;
                    cout<<"Habit's description: "<<h.description<<endl;
                    cout<<"Habit is archived"<<endl;
                    cout<<endl;
                    check=true;
                }
            }
            if(!check){
                cout<<"No archived habits"<<endl;
            }
        }
        else if(choice == 3){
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
        else{
            cout<<"Invalid choice"<<endl;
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

void archiveHabit(vector<Habit>& habits){
    cout<<"Enter the ID of the habit you want to archive: ";
    int archiveID;
    cin>>archiveID;
    bool check=false;
    for(Habit& h:habits){
        if(h.ID==archiveID && h.isActive==true){
            h.isActive=false;
            check=true;
            cout<<"Habit successfully archived"<<endl;
            break;
        }
        if(h.ID==archiveID && h.isActive==false){
            cout<<"Habit already archived"<<endl;
            check=true;
            break;
        }
    }
    if(check==false){
        cout<<"Habit ID does not exist"<<endl;
    }
}

void restoreHabit(vector<Habit>& habits){
    cout<<"Enter the ID of the habit you want to restore: ";
    int restoreID;
    bool check=false;
    cin>>restoreID;
    for(Habit& h: habits){
        if(h.ID == restoreID && !h.isActive){
            h.isActive=true;
            check = true;
            cout<<"Habit restored successfully!"<<endl;
            break;
        }
        else if(h.ID == restoreID && h.isActive){
            cout<<"Habit is already active"<<endl;
            check=true;
            break;
        }
    }
    if(!check){
        cout<<"Habit ID does not exist"<<endl;
    }
}

void deleteHabit(vector<Habit>& habits){
    cout<<"Enter the ID of the habit you want to permanently delete: ";
    int deleteID;
    bool check=false;
    cin>>deleteID;
    for(auto it=habits.begin(); it!=habits.end(); it++){
        if((*it).ID == deleteID){
            if((*it).isActive){
                cout<<"Habit is currently active. Confirm deletion(y/n): ";
            }
            else{
                cout<<"Habit is currently archived. Confirm deletion(y/n): ";
            }
            char choice;
            cin>>choice;
            if(choice=='y' || choice=='Y'){
                habits.erase(it);
                cout<<"Habit successfully deleted"<<endl;
            }
            else if(choice == 'n'|| choice=='N'){
                cout<<"Deletion cancelled"<<endl;
            }
            else{
                cout<<"Invalid choice"<<endl;
            }
            check=true;
            break;
        }
    }
    if(!check){
        cout<<"Habit ID does not exist"<<endl;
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
        cout<<"Choice 1: Add a new habit"<<endl<<"Choice 2: View habits"<<endl<<"Choice 3: Edit habit"<<endl<<"Choice 4: Archive a habit"<<endl<<"Choice 5: Restore a habit"<<endl<<"Choice 6: Permanently delete a habit"<<endl<<"Choice 7: Save & Exit"<<endl;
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
                archiveHabit(habits);
                break;
            }
            case 5:{
                restoreHabit(habits);
                break;
            }
            case 6:{
                deleteHabit(habits);
                break;
            }
            case 7:{
                cout<<"Exiting"<<endl;
                break;
            }
            default:{
                cout<<"Invalid Choice"<<endl;
            }
        }
    }

    while(choice!=7);
}