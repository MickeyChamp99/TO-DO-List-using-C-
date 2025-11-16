#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Task {
private:
    string title;
    bool isDone;

public:
    Task() {
        title = "";
        isDone = false;
    }

    void setTask(string t) {
        title = t;
        isDone = false;
    }

    void markDone() {
        isDone = true;
    }

    string getTitle() {
        return title;
    }

    bool getStatus() {
        return isDone;
    }

    string toFileString() {
        return title + "|" + (isDone ? "1" : "0");
    }
};

class ToDoList {
private:
    Task tasks[100];  // Fixed size array (max 100 tasks)
    int taskCount;
    string filename = "tasks.txt";

public:
    ToDoList() {
        taskCount = 0;
    }

    void addTask(string title) {
        if (taskCount < 100) {
            tasks[taskCount].setTask(title);
            taskCount++;
            cout << "Task added successfully!\n";
        } else {
            cout << "Task limit reached!\n";
        }
    }

    void showTasks() {
        if (taskCount == 0) {
            cout << "No tasks yet.\n";
            return;
        }
        cout << "\n--- To Do List ---\n";
        for (int i = 0; i < taskCount; i++) {
            cout << i + 1 << ". " << tasks[i].getTitle();
            cout << (tasks[i].getStatus() ? " ?" : " ?") << endl;
        }
    }

    void markTaskDone(int index) {
        if (index > 0 && index <= taskCount) {
            tasks[index - 1].markDone();
            cout << "Task marked as done!\n";
        } else {
            cout << "Invalid task number!\n";
        }
    }

    void deleteTask(int index) {
        if (index > 0 && index <= taskCount) {
            for (int i = index - 1; i < taskCount - 1; i++) {
                tasks[i] = tasks[i + 1];
            }
            taskCount--;
            cout << "Task deleted.\n";
        } else {
            cout << "Invalid task number!\n";
        }
    }

    void saveToFile() {
        ofstream file(filename);
        for (int i = 0; i < taskCount; i++) {
            file << tasks[i].toFileString() << endl;
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file(filename);
        if (!file) return;
        taskCount = 0;
        string line;
        while (getline(file, line) && taskCount < 100) {
            size_t sep = line.find("|");
            string title = line.substr(0, sep);
            bool done = (line.substr(sep + 1) == "1");
            tasks[taskCount].setTask(title);
            if (done) tasks[taskCount].markDone();
            taskCount++;
        }
        file.close();
    }
};

int main() {
    ToDoList todo;
    todo.loadFromFile();

    int choice;
    do {
        cout << "\n====== TO DO LIST ======\n";
        cout << "1. Add Task\n2. View Tasks\n3. Mark Task Done\n4. Delete Task\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            string title;
            cout << "Enter task: ";
            getline(cin, title);
            todo.addTask(title);
            break;
        }
        case 2:
            todo.showTasks();
            break;
        case 3: {
            int n;
            todo.showTasks();
            cout << "Enter task number to mark done: ";
            cin >> n;
            todo.markTaskDone(n);
            break;
        }
        case 4: {
            int n;
            todo.showTasks();
            cout << "Enter task number to delete: ";
            cin >> n;
            todo.deleteTask(n);
            break;
        }
        case 5:
            todo.saveToFile();
            cout << "Goodbye! Tasks saved.\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
