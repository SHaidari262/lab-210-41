#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include "Task.h"
using namespace std;

struct Node {
    Task* task;
    Node* next;
};

struct undoaction {
    Task task;
    bool removed;
};

stack<undoaction> undoStack;

struct comparetasks {
    bool operator()(Task* a, Task* b) {
        if (a->getPriority() == b->getPriority()) {
            return a->getDueDate() > b->getDueDate();
        }

        return a->getPriority() < b->getPriority();
    }
};

void addTask(Node*& head, Task* task) {
    Node* newNode = new Node();
    newNode->task = task;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newNode;
    }
}
void displayTasks(Node* head) {
    Node* current = head;

    while (current != nullptr) {
        cout << "Task ID: " << current->task->getId() << endl;
        cout << "Title: " << current->task->getTitle() << endl;
        cout << "Course: " << current->task->getCourse() << endl;
        cout << "Due Date: " << current->task->getDueDate() << endl;
        cout << "Priority: " << current->task->getPriority() << endl;
        cout << "Estimated Time: " << current->task->getEstimatedTime() << endl;
        cout << "Completed: " << (current->task->isCompleted() ? "Yes" : "No") << endl;
        cout << "--------------------" << endl;

        current = current->next;
    }
}

void removeTask(Node*& head, int id) {
    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->task->getId() == id) {
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }

            undoStack.push({*current->task, true});

            delete current->task;
            delete current;

            cout << "Task removed successfully." << endl;
            return;
        }

        previous = current;
        current = current->next;
    }

    cout << "Task not found." << endl;
}


  void markCompleted(Node* head, int id) {
    Node* current = head;

    while (current != nullptr) {
        if (current->task->getId() == id) {
            if (current->task->isCompleted()) {
                cout << "Task already completed." << endl;
                return;
            }

            undoStack.push({*current->task, false});
            current->task->setCompleted(true);

            cout << "Task marked as completed." << endl;
            return;
        }

        current = current->next;
    }

    cout << "Task not found." << endl;
}

void nextUrgentTask(Node* head) {
    priority_queue<Task*, vector<Task*>, comparetasks> tasks;

    Node* current = head;

    while (current != nullptr) {
        if (!current->task->isCompleted()) {
            tasks.push(current->task);
        }

        current = current->next;
    }

    if (tasks.empty()) {
        cout << "No remaining tasks." << endl;
        return;
    }

    Task* next = tasks.top();

    cout << "Next urgent task:" << endl;
    cout << "Task ID: " << next->getId() << endl;
    cout << "Title: " << next->getTitle() << endl;
    cout << "Course: " << next->getCourse() << endl;
    cout << "Priority: " << next->getPriority() << endl;
    cout << "Due Date: " << next->getDueDate() << endl;
}

void undoTask(Node*& head) {
    if (undoStack.empty()) {
        cout << "Nothing to undo." << endl;
        return;
    }

    undoaction last = undoStack.top();
    undoStack.pop();

    if (last.removed) {
        addTask(head, new Task(last.task));
        cout << "Deleted task restored." << endl;
    } else {
        Node* current = head;

        while (current != nullptr) {
            if (current->task->getId() == last.task.getId()) {
                current->task->setCompleted(
                    last.task.isCompleted()
                );

                cout << "Completion undone." << endl;
                return;
            }

            current = current->next;
        }
    }
}  

 int main() {
    Node* head = nullptr;

    // Load student tasks
    addTask(head, new Task(1, "Math Homework", "Math", "2026-12-10", 3, 2.5, false));

    addTask(head, new Task(2, "Study Final Exam", "Psychology", "2026-12-11", 5, 3.0, false));

    addTask(head, new Task(3, "Lab 40", "Computer Science", "2026-12-09", 5, 2.0, false));

  
    addTask(head, new Task(4, "Lab 41", "Computer Science", "2026-12-10", 5, 2.0, false));

    addTask(head, new Task(5, "Lab 42", "Computer Science", "2026-12-11", 5, 3.0, false));

    addTask(head, new Task(6, "Practice Speech", "Communication", "2026-12-10", 4, 1.5, false));

    addTask(head, new Task(7, "Review Chapter 12", "Psychology", "2026-12-11", 3, 1.0, false));
    addTask(head, new Task(8, "Review Notes", "Math", "2026-12-12", 3, 1.5, false));

    addTask(head, new Task(9, "Write Essay", "English", "2026-12-13", 4, 2.0, false));
    addTask(head, new Task(10, "Study Derivatives", "Math", "2026-12-14", 4, 2.0, false));
    addTask(head, new Task(11, "Review Integrals", "Math", "2026-12-14", 4, 2.0, false));

    addTask(head, new Task(12, "Practice C++", "Computer Science", "2026-12-11", 5, 2.0, false));

    addTask(head, new Task(13, "Review Linked Lists", "Computer Science", "2026-12-10", 4, 1.5, false));

    addTask(head, new Task(14, "Study Hash Tables", "Computer Science", "2026-12-11", 4, 2.0, false));

    addTask(head, new Task(15, "Speech Reflection", "Communication", "2026-12-12", 3, 1.0, false));

    addTask(head, new Task(16, "Practice Debate", "Communication", "2026-12-13", 3, 1.5, false));

    addTask(head, new Task(17, "Review Chapter 13", "Psychology", "2026-12-11", 4, 2.0, false));

    addTask(head, new Task(18, "Study Memory", "Psychology", "2026-12-12", 3, 1.5, false));

    addTask(head, new Task(19, "Reading Assignment", "English", "2026-12-13", 3, 1.0, false));

    addTask(head, new Task(20, "Grammar Practice", "English", "2026-12-14", 2, 1.0, false)); 

    
    int choice;
    int nextId = 21;

do {
    cout << "\n===== Student Task Manager =====" << endl;
    cout << "1. Display all tasks" << endl;
    cout << "2. Add task" << endl;
    cout << "3. Remove task" << endl;
    cout << "4. Mark completed" << endl;
    cout << "5. Next urgent task" << endl;
    cout << "6. Undo" << endl;
    cout << "7. Search task (coming soon)" << endl;
    cout << "8. Edit task (coming soon)" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter your choice: ";

    if (!(cin >> choice)) {
        break;
    }

    switch (choice) {
        case 1:
            displayTasks(head);
            break;

        case 2: {
    string title, course, dueDate;
    int priority;
    double estimatedTime;

    cout << "Enter task title: ";
    getline(cin >> ws, title);

    cout << "Enter course: ";
    getline(cin, course);

    cout << "Enter due date (YYYY-MM-DD): ";
    cin >> dueDate;

    cout << "Enter priority (1-5): ";
    cin >> priority;

    cout << "Enter estimated hours: ";
    cin >> estimatedTime;

    if (!cin || priority < 1 || priority > 5 || estimatedTime < 0) {
        cout << "Invalid task information." << endl;
        break;
    }

    addTask(head, new Task(nextId++, title, course,
                         dueDate, priority, estimatedTime, false));

    cout << "Task added successfully." << endl;
    break;
}

        case 3: {
            int id;
            cout << "Enter task ID: ";
            if (cin >> id) {
                removeTask(head, id);
            }
            break;
        }

       case 4: {
    int id;
    cout << "Enter task ID: ";
    if (cin >> id) {
        markCompleted(head, id);
    }
    break;
}

case 5:
    nextUrgentTask(head);
    break;

case 6:
    undoTask(head);
    break;

case 7:
case 8:
    cout << "Coming soon!" << endl;
    break;

        case 9:
            cout << "Goodbye!" << endl;
            break;

        default:
            cout << "Invalid choice." << endl;
    }

} while (choice != 9 && cin);

    // Clean up memory
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp->task;
        delete temp;
    }

    return 0;
}