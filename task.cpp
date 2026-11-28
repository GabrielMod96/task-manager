#include <cstddef>
#include <cstdio>
#include <ios>
#include <iostream>
#include <ostream>
#include<vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
using namespace  std;


struct task{
    string name;
    string msg;
    int p;
    bool check;
};


const string File = "TASK.txt";



void  load_task(vector<task>& t){
    ifstream file (File);
    if(!file.is_open()){
        return;
    }

    string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string name, msg, pStr, checkStr;

            if (getline(ss, name, '|') &&
                getline(ss, msg, '|') &&
                getline(ss, pStr, '|') &&
                getline(ss, checkStr)) {
                task task;
                task.name = name;
                task.msg = msg;
                task.p = stoi(pStr);
                task.check = (checkStr == "1");
                t.push_back(task);
            }
    }
}

void save_task(vector<task>task){



    ofstream file(File);
        if (!file.is_open()) {
            cerr << "Error saving tasks." << endl;
            return;
        }

        for (const auto& t : task) {
            file << t.name << "|" << t.msg << "|" << t.p << "|" << (t.check ? 1 : 0) << "\n";
        }
}


void list_task(vector<task> tasks){

    if (tasks.empty()) {
            cout << "empty list." << endl;
            return;
        }

        cout << "\n--- YOUR TASK ---" << endl;
        for (size_t i = 0; i < tasks.size(); ++i) {
            cout << (i + 1) << ". [" << (tasks[i].check ? "X" : " ") << "] "
                 << tasks[i].name << " (Priority : " << tasks[i].p << ") - "
                 << tasks[i].msg << endl;
        }
}


void add_task(vector<task>& tasks) {
    task t;
    cout << "Task name: ";
    getline(cin >> ws, t.name);

    cout << "Message/description: ";
    getline(cin >> ws, t.msg);

    cout << "Priority (number): ";
    while (!(cin >> t.p)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid number. Please try again";
    }

    t.check = false;
    tasks.push_back(t);
    save_task(tasks);

}


void check_task(vector<task>& t) {
    if (t.empty()) {
        cout << "empty list" << endl;
        return;
    }

    list_task(t);
    size_t ind;
    cout << "Task number to mark as completed: ";
    if (!(cin >> ind) || ind == 0 || ind > t.size()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid task number" << endl;
        return;
    }

    t[ind - 1].check = true;
    save_task(t);
    cout << "Task marked as completed!" << endl;
}


void priority_task(vector<task> t){

    if(t.empty()){
        cerr<<"list empty";
        return;
    }

    cout<<"Enter the priority number."<<endl;
    int pri;
    cin>> pri;


     bool found = false;

     for(const auto & t: t){
         if(t.p == pri){
             cout << "[" << (t.check ? "X" : " ") << "] " << t.name << " - " << t.msg << endl;
             found = true;
         }
     }

     if(!found){
         cout<<"No tasks found with priority"<< pri<<"."<<endl;
     }
}

void remove(vector<task>t){
   if(t.empty()){
       cerr<<"list empty";
       return;
   }

     list_task(t);
    size_t ind;
    cout<<"Enter the task number to remove."<<endl;
    cin>> ind;
    if (ind < 1 || ind > static_cast<int>(t.size())) {
            cout << "Numero invalido." << endl;
            return;
        }
    t.erase(t.begin() + (ind -1));
    list_task(t);
    save_task(t);
}


void menu(){

    vector<task> task;
  list_task(task);

  int op = -1;
  while (op != 0) {
      cout << "\n=== TASK MANAGER ===" << endl;
         cout<<"1-add-task"<<endl;
         cout<<"2-list-task"<<endl;
         cout<<"3-save-task"<<endl;
         cout<<"4-check-task"<<endl;
         cout<<"5-remove"<<endl;
         cout<<"6-priority_task"<<endl;
         cout<<"7-load_task"<<endl;
         cout<< "0-exit"<<endl;
         cout<<"Input a number"<<endl;

      if (!(cin >> op)) {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Invalid entry" << endl;
          continue;
      }

      switch (op) {
          case 1: add_task(task); break;
          case 2: list_task(task); break;
          case 3: save_task(task); cout << "save" << endl; break;
          case 4: check_task(task); break;
          case 5: remove(task); break;
          case 6: priority_task(task); break;
          case 7: load_task(task);
          case 0: cout << "Exit" << endl; break;
          default: cout << "invalid option" << endl; break;
      }
  }

}

int main() {

    menu();
    return 0;
}
