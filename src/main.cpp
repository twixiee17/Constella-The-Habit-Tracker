#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>
#include <ctime>
using namespace std;

struct Habit{
    string name;
    string description;
    int ID;
    bool isActive;
    string creationDate;
    vector<int> scheduledDays;
};

struct Record{
    int habitID;
    string date;
    string status;
};

void addHabit(vector<Habit>& habits, int& nextID){
    Habit h1;
    cout<<"Enter the habit's name: ";
    getline(cin, h1.name);
    cout<<"Enter its description: ";
    getline(cin, h1.description);
    cout<<"Choose the schedule: "<<endl<<"Choice 1: Daily"<<endl<<"Choice 2: Custom Weekdays"<<endl;
    int choice;
    cin>>choice;
    if(choice==1){
        h1.scheduledDays={0,1,2,3,4,5,6};
    }
    else if(choice==2){
        cout<<"Enter no. of days: ";
        int noOfDays;
        cin>>noOfDays;
        cout<<"Select days:"<<endl<<"Choice 0: Sunday"<<endl<<"Choice 1: Monday"<<endl<<"Choice 2: Tuesday"<<endl<<"Choice 3: Wednesday"<<endl<<"Choice 4: Thursday"<<endl<<"Choice 5: Friday"<<endl<<"Choice 6: Saturday"<<endl;
        for(int i=0; i<noOfDays; i++){
            int day;
            cout<<"Enter weekday number: ";
            cin>>day;
            h1.scheduledDays.push_back(day);
        }
    }
    else{
        cout<<"Invalid choice"<<endl;
        return;
    }
    h1.ID = nextID;
    nextID++;
    h1.isActive=true;
    habits.push_back(h1);
    cout<<"Habit saved successfully"<<endl;
}

void displaySchedule(const vector<int>& scheduledDays){
    if(scheduledDays.empty()){
        cout<<"No days selected"<<endl;
        return;
    }
    string weekdays[]= {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    for(auto it=scheduledDays.begin(); it!=scheduledDays.end(); it++){
        cout<<weekdays[*it];
        if(it!=scheduledDays.end()-1){
            cout<<", ";
        }
    }
    cout<<endl;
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
                    cout<<"Habit's schedule: ";
                    displaySchedule(h.scheduledDays);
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
                    cout<<"Habit's schedule: ";
                    displaySchedule(h.scheduledDays);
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
                cout<<"Habit's schedule: ";
                displaySchedule(h.scheduledDays);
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
            cout<<"Choose the new schedule: "<<endl<<"Choice 1: Daily"<<endl<<"Choice 2: Custom Weekdays"<<endl;
            int choice;
            cin>>choice;
            if(choice==1){
                h.scheduledDays={0,1,2,3,4,5,6};
            }
            else if(choice==2){
                cout<<"Enter no. of days: ";
                int noOfDays;
                cin>>noOfDays;
                cout<<"Select days:"<<endl<<"Choice 0: Sunday"<<endl<<"Choice 1: Monday"<<endl<<"Choice 2: Tuesday"<<endl<<"Choice 3: Wednesday"<<endl<<"Choice 4: Thursday"<<endl<<"Choice 5: Friday"<<endl<<"Choice 6: Saturday"<<endl;
                h.scheduledDays.clear();
                for(int i=0; i<noOfDays; i++){
                    int day;
                    cout<<"Enter weekday number: ";
                    cin>>day;
                    h.scheduledDays.push_back(day);
                }
            }
            else{
                cout<<"Invalid choice"<<endl;
                return;
            }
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

int getTodayWeekday(){
    time_t now= time(nullptr);
    tm* localTime = localtime(&now);
    return localTime->tm_wday;
}

string getTodayDate(){
    time_t now=time(nullptr);
    tm* localTime=localtime(&now);
    char date[11];
    strftime(date, sizeof(date), "%Y-%m-%d", localTime);
    return date;
}

void trackToday(const vector<Habit>& habits, vector<Record>& records){
    cout<<"Today's date is: ";
    cout<<getTodayDate();
    cout<<endl;
    string weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday","Thursday", "Friday", "Saturday"};
    cout<<"Today's Weekday is: "<<weekdays[getTodayWeekday()]<<endl;
    cout<<endl;
    cout<<"Today's scheduled habits are: "<<endl;
    for(auto it=habits.begin(); it!=habits.end(); it++){
        if((*it).isActive){
            for(auto a=(*it).scheduledDays.begin(); a!=(*it).scheduledDays.end(); a++){
                if(*a==getTodayWeekday()){
                    cout<<"Habit ID: "<<(*it).ID<<endl;
                    cout<<"Habit's name: "<<(*it).name<<endl;
                    cout<<"Did you complete this habit today?"<<endl;
                    int choice;
                    cout<<"Choice 1: Completed"<<endl<<"Choice 2: Missed"<<endl<<"Choice 3: Skipped"<<endl;
                    cin>>choice;
                    Record r1;
                    bool check=true;
                    switch(choice){
                        case 1:{
                            r1.status = "Completed";
                            break;
                        }
                        case 2:{
                            r1.status = "Missed";
                            break;
                        }
                        case 3:{
                            r1.status = "Skipped";
                            break;
                        }
                        default:{
                            cout<<"Invalid choice"<<endl;
                            check=false;
                        }
                    }
                    if(check){
                        r1.date = getTodayDate();
                        r1.habitID = (*it).ID;
                        records.push_back(r1);
                    }
                }
            }
             
        }
    }
}

void Welcome(){
    cout<<"=================CONSTELLA================"<<endl;
    cout<<"Welcome to Constella- The Habit Tracker where you can easily track your daily habits, create schedules, stay consistent and much more."<<endl;
}

int main(){
    Welcome();
    vector<Habit> habits;
    vector<Record> records;
    int nextID=1;
    int choice;

    do{
        cout<<"Choice 1: Add a new habit"<<endl<<"Choice 2: View habits"<<endl<<"Choice 3: Edit habit"<<endl<<"Choice 4: Archive a habit"<<endl<<"Choice 5: Restore a habit"<<endl<<"Choice 6: Permanently delete a habit"<<endl<<"Choice 7: Track today's habits"<<endl<<"Choice 8: Exit"<<endl;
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
                trackToday(habits, records);
                break;
            }
            case 8:{
                cout<<"Exiting"<<endl;
                break;
            }
            default:{
                cout<<"Invalid Choice"<<endl;
            }
        }
    }

    while(choice!=8);
}