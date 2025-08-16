#include <iostream>
#include <limits>
using namespace std;

class Hotel {
private:
    struct Node {
        int id, date;
        string name, roomtype;
        Node *next;
        Node() : id(0), date(0), name(""), roomtype(""), next(NULL) {}
    };

public:
    Node *head = NULL;
    void insert();
    void menu();
    void update();
    void search();
    void del();
    void sort();
    void show();
};

// Menu function
void Hotel::menu() {
    int choice;
    while (true) {
        cout << "\n\tWelcome To Hotel Management System Application\n";
        cout << "\n\t_____Hotel Management System____\n";
        cout << "\nS.No\tFunctions\t\tDescription\n";
        cout << "1\tAllocation Room\t\tInsert New Room\n";
        cout << "2\tSearch Room\t\tSearch room with roomID\n";
        cout << "3\tUpdate Room\t\tUpdate Room Record\n";
        cout << "4\tDelete Room\t\tDelete Room with RoomId\n";
        cout << "5\tShow Room Records\tShow Room Records\n";
        cout << "6\tExit\n";

        cout << "Enter your Choice: ";
        cin >> choice;

        if (cin.fail()) {  // handle invalid input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1-6.\n";
            continue;
        }

        switch (choice) {
            case 1: insert(); break;
            case 2: search(); break;
            case 3: update(); break;
            case 4: del(); break;
            case 5: sort(); show(); break;
            case 6: exit(0);
            default: cout << "Invalid Choice! Please enter 1-6.\n";
        }
    }
}

// Insert a new room
void Hotel::insert() {
    Node *new_node = new Node;

    cout << "\nEnter Room ID: ";
    cin >> new_node->id;
    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, new_node->name);

    cout << "Enter Allocated Date: ";
    cin >> new_node->date;
    cin.ignore();

    cout << "Enter Room Type (single/double/twin): ";
    getline(cin, new_node->roomtype);

    if (head == NULL) {
        head = new_node;
    } else {
        Node *ptr = head;
        while (ptr->next != NULL) {
            ptr = ptr->next;
        }
        ptr->next = new_node;
    }
    cout << "\nNew Room Inserted Successfully!\n";
}

// Search for a room
void Hotel::search() {
    if (head == NULL) {
        cout << "\nNo records found.\n";
        return;
    }

    int t_id;
    cout << "\nEnter Room ID to Search: ";
    cin >> t_id;

    Node *ptr = head;
    while (ptr != NULL) {
        if (ptr->id == t_id) {
            cout << "\nRoom ID: " << ptr->id;
            cout << "\nCustomer Name: " << ptr->name;
            cout << "\nRoom Allocation Date: " << ptr->date;
            cout << "\nRoom Type: " << ptr->roomtype << "\n";
            return;
        }
        ptr = ptr->next;
    }
    cout << "\nRoom not found!\n";
}

// Update a room
void Hotel::update() {
    if (head == NULL) {
        cout << "\nNo records found.\n";
        return;
    }

    int t_id;
    cout << "\nEnter Room ID to Update: ";
    cin >> t_id;
    cin.ignore();

    Node *ptr = head;
    while (ptr != NULL) {
        if (ptr->id == t_id) {
            cout << "Enter New Room ID: ";
            cin >> ptr->id;
            cin.ignore();

            cout << "Enter New Customer Name: ";
            getline(cin, ptr->name);

            cout << "Enter New Allocated Date: ";
            cin >> ptr->date;
            cin.ignore();

            cout << "Enter New Room Type: ";
            getline(cin, ptr->roomtype);

            cout << "\nRecord Updated Successfully!\n";
            return;
        }
        ptr = ptr->next;
    }
    cout << "\nRoom not found!\n";
}

// Delete a room
void Hotel::del() {
    if (head == NULL) {
        cout << "\nNo records found.\n";
        return;
    }

    int t_id;
    cout << "\nEnter Room ID to Delete: ";
    cin >> t_id;

    if (head->id == t_id) {
        Node *temp = head;
        head = head->next;
        delete temp;
        cout << "Room Deleted Successfully!\n";
        return;
    }

    Node *pre = head;
    Node *ptr = head->next;
    while (ptr != NULL) {
        if (ptr->id == t_id) {
            pre->next = ptr->next;
            delete ptr;
            cout << "Room Deleted Successfully!\n";
            return;
        }
        pre = ptr;
        ptr = ptr->next;
    }
    cout << "\nRoom not found!\n";
}

// Show all rooms
void Hotel::show() {
    if (head == NULL) {
        cout << "\nNo records found.\n";
        return;
    }

    Node *ptr = head;
    while (ptr != NULL) {
        cout << "\nRoom ID: " << ptr->id;
        cout << "\nCustomer Name: " << ptr->name;
        cout << "\nAllocated Date: " << ptr->date;
        cout << "\nRoom Type: " << ptr->roomtype << "\n";
        ptr = ptr->next;
    }
}

// Sort rooms by ID
void Hotel::sort() {
    if (head == NULL || head->next == NULL) return;

    int t_id, t_date;
    string t_name, t_roomtype;

    for (Node *i = head; i->next != NULL; i = i->next) {
        for (Node *j = head; j->next != NULL; j = j->next) {
            if (j->id > j->next->id) {
                // Swap data
                t_id = j->id; t_name = j->name; t_date = j->date; t_roomtype = j->roomtype;
                j->id = j->next->id; j->name = j->next->name; j->date = j->next->date; j->roomtype = j->next->roomtype;
                j->next->id = t_id; j->next->name = t_name; j->next->date = t_date; j->next->roomtype = t_roomtype;
            }
        }
    }
}

// Main function
int main() {
    Hotel h;
    h.menu();
}
