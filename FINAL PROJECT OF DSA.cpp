#include <iostream>
#include <string>
using namespace std;

class CourseNode {
public:
    string courseName;
    int capacity;
    int currentEnrollment;
    int waitlistSize;
    string* waitlist;
    int front;
    int rear;
    CourseNode* left;
    CourseNode* right;

    CourseNode(string name) {
        courseName = name;
        capacity = 50;
        currentEnrollment = 0;
        waitlistSize = 0;
        front = 0;
        rear = 0;
        left = NULL;
        right = NULL;
        waitlist = new string[capacity]; // Dynamic array
    }

    ~CourseNode() {
        delete[] waitlist; // Destructor
    }
};

class Node {
public:
    string studentName;
    string courseName;
    Node* next;

    Node(string student, string course) {
        studentName = student;
        courseName = course;
        next = NULL;
    }
};

class Department {
    struct Action {
        string studentName;
        string courseName;
        string actionType; // "enroll" or "drop"
    };

    Action actionStack[100]; // Array-based stack
    int top;

public:
    Node* studentListHead;

    Department() {
        top = -1;
        studentListHead = NULL;
    }

    void pushAction(const string& studentName, const string& courseName, const string& actionType) {
        if (top >= 99) {
            cout << "Undo stack is full. Cannot store more actions.\n";
            return;
        }
        top++;
        actionStack[top] = {studentName, courseName, actionType};
    }

    Action popAction() {
        if (top < 0) {
            cout << "Undo stack is empty. No actions to undo.\n";
            return {"", "", ""};
        }
        return actionStack[top--];
    }

    void addStudentToList(const string& studentName, const string& courseName) {
        Node* new_Node = new Node(studentName, courseName);
        if (studentListHead == NULL) {
            studentListHead = new_Node;
        } else {
            Node* temp = studentListHead;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = new_Node;
        }
    }

    void removeStudentFromList(const string& studentName, const string& courseName) {
        Node* nodeptr = studentListHead;
        Node* prev = NULL;

        while (nodeptr != NULL) {
            if (nodeptr->studentName == studentName && nodeptr->courseName == courseName) {
                if (prev == NULL) {
                    studentListHead = nodeptr->next;
                } else {
                    prev->next = nodeptr->next;
                }
                delete nodeptr;
                return;
            }
            prev = nodeptr;
            nodeptr = nodeptr->next;
        }
    }

    void displayTimetable(const string& courseName) {
        if (courseName == "DSA") {
            cout << "Timetable for DSA: Monday and Thursday, 8:00 AM - 9:00 AM\n";
        } else if (courseName == "SE") {
            cout << "Timetable for SE: Monday and Friday, 10:00 AM - 11:00 AM\n";
        } else if (courseName == "COAL") {
            cout << "Timetable for COAL: Tuesday and Thursday, 9:00 AM - 10:00 AM\n";
        } else if (courseName == "AI") {
            cout << "Timetable for AI: Wednesday and Friday, 11:00 AM - 12:00 PM\n";
        } else {
            cout << "Timetable not available for this course.\n";
        }
    }

    void enrollStudent(CourseNode* course, const string& studentName) {
        if (course->currentEnrollment < course->capacity) {
            course->currentEnrollment++;
            addStudentToList(studentName, course->courseName);
            pushAction(studentName, course->courseName, "enroll");
            cout << studentName << " successfully enrolled in " << course->courseName << "!\n";
            displayTimetable(course->courseName);
        } else {
            course->waitlist[course->rear] = studentName;
            course->rear++;
            course->waitlistSize++;
            cout << studentName << " added to the waitlist for " << course->courseName << ".\n";
        }
    }

    void dropStudent(CourseNode* course, const string& studentName) {
        Node* temp = studentListHead;
        bool studentFound = false;

        while (temp != NULL) {
            if (temp->studentName == studentName && temp->courseName == course->courseName) {
                studentFound = true;
                break;
            }
            temp = temp->next;
        }

        if (studentFound) {
            if (course->currentEnrollment > 0) {
                course->currentEnrollment--;
                removeStudentFromList(studentName, course->courseName);
                pushAction(studentName, course->courseName, "drop");
                cout << studentName << " removed from " << course->courseName << ".\n";

                if (course->waitlistSize > 0) {
                    string nextStudent = course->waitlist[course->front];
                    course->front++;
                    course->waitlistSize--;
                    enrollStudent(course, nextStudent);
                }
            } else {
                cout << "No students are currently enrolled in " << course->courseName << ".\n";
            }
        } else {
            cout << "Student " << studentName << " not found in " << course->courseName << ".\n";
        }
    }

    CourseNode* createDepartmentTree() {
        CourseNode* root = new CourseNode("");
        root->left = new CourseNode("DSA");
        root->right = new CourseNode("AI");
        root->left->left = new CourseNode("COAL");
        root->right->right = new CourseNode("SE");
        return root;
    }

    CourseNode* searchCourse(CourseNode* root, const string& courseName) {
        if (root == NULL || root->courseName == courseName) {
            return root;
        }
        CourseNode* leftSearch = searchCourse(root->left, courseName);
        if (leftSearch) {
            return leftSearch;
        }
        return searchCourse(root->right, courseName);
    }

    void undoLastAction(CourseNode* departmentTree) {
        if (top < 0) {
            cout << "No actions to undo.\n";
            return;
        }

        Action lastAction = popAction();
        string studentName = lastAction.studentName;
        string courseName = lastAction.courseName;
        string actionType = lastAction.actionType;

        CourseNode* course = searchCourse(departmentTree, courseName);

        if (!course) {
            cout << "Course not found. Cannot undo action.\n";
            return;
        }

        if (actionType == "enroll") {
            dropStudent(course, studentName);
            cout << "Undo: " << studentName << " removed from " << courseName << ".\n";
        } else if (actionType == "drop") {
            enrollStudent(course, studentName);
            cout << "Undo: " << studentName << " re-enrolled in " << courseName << ".\n";
        }
    }

    void displayCourses(CourseNode* root) {
        if (root == NULL) {
            return;
        }
        cout << root->courseName << endl;
        displayCourses(root->left);
        displayCourses(root->right);
    }

    void displayStudentList() {
        Node* temp = studentListHead;
        cout << "Students and their courses:\n";
        while (temp != NULL) {
            cout << "- " << temp->studentName << " in " << temp->courseName << "\n";
            temp = temp->next;
        }
    }

    void mainMenu() {
        CourseNode* departmentTree = createDepartmentTree();
        int choice;
        do {
            cout << "\n=== Main Menu ===\n";
            cout << "1. View Department\n";
            cout << "2. View Courses in Department\n";
            cout << "3. Enroll Student in Course\n";
            cout << "4. Drop Student from Course\n";
            cout << "5. Undo Last Action\n";
            cout << "6. Display Student List\n";
            cout << "0. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;
            switch (choice) {
                case 1:
                    cout << "Department: AI Department\n";
                    break;
                case 2:
                    cout << "Courses under AI Department:\n";
                    displayCourses(departmentTree);
                    break;
                case 3: {
                    string courseName, studentName;
                    cout << "Enter course name: ";
                    cin.ignore();
                    getline(cin, courseName);
                    cout << "Enter student name: ";
                    getline(cin, studentName);
                    CourseNode* course = searchCourse(departmentTree, courseName);
                    if (course) {
                        enrollStudent(course, studentName);
                    } else {
                        cout << "Course not found.\n";
                    }
                    break;
                }
                case 4: {
                    string courseName, studentName;
                    cout << "Enter course name: ";
                    cin.ignore();
                    getline(cin, courseName);
                    cout << "Enter student name: ";
                    getline(cin, studentName);
                    CourseNode* course = searchCourse(departmentTree, courseName);
                    if (course) {
                        dropStudent(course, studentName);
                    } else {
                        cout << "Course not found.\n";
                    }
                    break;
                }
                case 5:
                    undoLastAction(departmentTree);
                    break;
                case 6:
                    displayStudentList();
                    break;
                case 0:
                    cout << "Exiting...\n";
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    Department department;
    department.mainMenu();
    return 0;
}

