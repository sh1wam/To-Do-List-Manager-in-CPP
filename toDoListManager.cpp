#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Task
{
    string description;
    bool completed;
};

void displayMenu();
void addTask(vector<Task> &tasks);
void viewTask(const vector<Task> &tasks);
void markTaskComplete(vector<Task> &tasks);
void removeTask(vector<Task> &tasks);
void saveTaskToFile(const vector<Task> &tasks, const string &filename);
void loadTasksFromFile(vector<Task> &tasks, const string &filename);

const string FILENAME = "tasks.txt";

int main()
{
    vector<Task> tasks;

    loadTasksFromFile(tasks, FILENAME);

    int choice;

    while (true)
    {
        displayMenu();
        cout << "Enter Your Choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input. Please enter a number \n"
                 << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            addTask(tasks);
            break;

        case 2:
            viewTask(tasks);
            break;
        case 3:
            markTaskComplete(tasks);
            break;
        case 4:
            removeTask(tasks);
            break;
        case 5:
            saveTaskToFile(tasks, FILENAME);
            cout << "Tasks Saved!" << endl;
            return 0;

        default:
            cout << "\nInvalid choice. Please try again." << endl;
            break;
        }
    }
    return 0;
}

void displayMenu()
{
    cout << "===== To-Do List Manager =====" << endl;
    cout << "1. Add Task" << endl;
    cout << "2. View All Tasks" << endl;
    cout << "3. Mark Task as Complete" << endl;
    cout << "4. Remove Task" << endl;
    cout << "5. Save and Exit" << endl;
    cout << "==============================" << endl;
}

void addTask(vector<Task> &tasks)
{
    cout << "Enter the task description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string description;
    getline(cin, description);

    tasks.push_back({description, false});
    cout << "Task added successfully!" << endl;
}

void viewTask(const vector<Task> &tasks)
{
    cout << "----- Your Tasks ------" << endl;
    if (tasks.empty())
    {
        cout << "Your To-Do-List is empty" << endl;
    }
    else
    {
        for (size_t i = 0; i < tasks.size(); i++)
        {
            cout << i + 1 << ". " << (tasks[i].completed ? "[X]" : "[]") << tasks[i].description << endl;
        }
    }
    cout << "----------------" << endl;
}

void markTaskComplete(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to mark." << endl;
        return;
    }

    viewTask(tasks);
    cout << "Enter the number of the task to mark as complete: ";
    int taskNum;
    cin >> taskNum;

    if (cin.fail() || taskNum < 1 || taskNum > tasks.size())
    {
        cout << "X - Invalid task number" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    else
    {
        tasks[taskNum - 1].completed = true;
        cout << "Task Marked as complete!" << endl;
    }
}

void removeTask(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to remove." << endl;
        return;
    }

    viewTask(tasks);
    cout << "Enter the number of the task to remove: ";
    int taskNum;
    cin >> taskNum;

    if (cin.fail() || taskNum < 1 || taskNum > tasks.size())
    {
        cout << "Invalid Task Number";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    else
    {
        tasks.erase(tasks.begin() + (taskNum)-1);
        cout << "Task removed successfully" << endl;
    }
}

void saveTaskToFile(const vector<Task> &tasks, const string &filename)
{
    ofstream outFile(filename);
    if (!outFile.is_open())
    {
        cerr << "Error: Could not open the file for writing." << endl;
        return;
    }

    for (const auto &task : tasks)
    {
        outFile << task.completed << " " << task.description << endl;
    }
    outFile.close();
}

void loadTasksFromFile(vector<Task> &tasks, const string &filename)
{
    ifstream inFile(filename);
    if (!inFile.is_open())
    {
        return;
    }

    bool status;
    string description;

    while (inFile >> status)
    {
        inFile.get();
        getline(inFile, description);
        if (!description.empty())
        {
            tasks.push_back({description, status});
        }
    }
    inFile.close();
}