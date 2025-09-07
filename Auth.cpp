//EPI PECK
//GITHUB AND HARD COPY 

// Lab 1: Singly Linked List for Username/Password storage

// Goal: Implement a simple credential store using a singly linked list

// Instructions:
// 1) Search for "TODO" and implement each function.
// 2) Build & run:   g++ -std=c++17 -O2 -Wall linked_list_lab.cpp -o lab && ./lab
// 3) Do not change function signatures

// NOTE: In the real world, NEVER store plaintext passwords.


// ADD HEADER FILES HERE
#include <iostream>
using namespace std;

// -----------------------------
// Data Model
// -----------------------------

struct User {
    string username;
    string password; 
    User* next;
    
    User(string u, string p) {
        username = u;
        password = p;
        next = nullptr;
    }
};
// -----------------------------
// Core API — implement these
// -----------------------------

bool insertUser(User*& head, const string& username, const string& password);
User* findUser(User* head, const string& username);
bool authenticate(User* head, const string& username, const string& password);
bool removeFront(User*& head);
bool removeByUsername(User*& head, const string& username);
void clearList(User*& head);
size_t size(User* head);
void printUsers(User* head);

int main() {
    // Write code here to test your implementation
    User* head = nullptr;

    cout << "=== Inserting Users ===" << endl;
    insertUser(head, "Yessenia", "A1iC3#2023!");
    insertUser(head, "Lewis", "B0bSecure!456");
    insertUser(head, "charlie", "Ch@rlie_987");
    insertUser(head, "dave", "D@v3$trongPWD");

    // Attempt duplicate insertion
    if (!insertUser(head, "Lewis", "B0bSecure!456")) { // inserted duplicate user, should fail. 
        cout << "Duplicate user 'lewis' not inserted." << endl;
    }

    cout << "\n=== Current List ===" << endl;
    printUsers(head);

    cout << "\nSize of list: " << size(head) << endl;

    cout << "\n=== Authentication Tests ===" << endl;
    cout << "Authenticating Lewis/B0bSecure!456: " 
         << (authenticate(head, "Lewis", "B0bSecure!456") ? "Success" : "Fail") << endl;

    cout << "Authenticating Lewis/wrongPassword: " 
         << (authenticate(head, "Lewis", "wrongPassword") ? "Success" : "Fail") << endl;

    cout << "\n=== Find User ===" << endl;
    User* found = findUser(head, "charlie");
    if (found) {
        cout << "Found user: " << found->username << endl;
    } else {
        cout << "User not found." << endl;
    }

    cout << "\n=== Remove Front ===" << endl;
    removeFront(head);
    printUsers(head);
    cout << "Size after removeFront: " << size(head) << endl;

    cout << "\n=== Remove by Username: 'charlie' ===" << endl;
    removeByUsername(head, "charlie");
    printUsers(head);
    cout << "Size after removeByUsername: " << size(head) << endl;

    cout << "\n=== Clear List ===" << endl;
    clearList(head);
    printUsers(head);
    cout << "Size after clearList: " << size(head) << endl;
    
    return 0;
}

// -----------------------------
// Core API — implement these
// -----------------------------

// Inserts a new (username, password) at the END of the list.
// If username already exists, do NOT insert a duplicate; return false.
// Otherwise insert and return true.
// runtime O(n) traversing list if list is not empty. 
bool insertUser(User*& head, const string& username, const string& password) {
    // TODO: implement
    if(head == nullptr) {
        head =  new User(username, password); // Utilized this way due to that fact that if a user entered is the same as first user then a duplicated node would be produced. 
        return true;
    }
    User *current = head;
    // traversing with temp val "current"
    while(current != nullptr){
        // checking for duplicates, which returns false
        if(current->username == username) {
            return false;
        }
        if (current->next == nullptr) {
            break; // break because this is a bool function. Can't just return. 
        }
        current = current->next;
    }
    current->next = new User(username, password);
    return true;
}

// Returns pointer to the node with matching username; otherwise nullptr.
// Runtime: O(n)
User* findUser(User* head, const string& username) {
    // TODO: implement
    User *temp = head;
    while (temp != nullptr) {
        // creates temp node to traverse above, condition below to 
        // test if temp points to the same user that was entered. 
        if(temp->username == username) {
            return temp;
        }
        temp = temp->next; // traversing the list Big O(n) (list could be long)
    }
    return nullptr;
}

// Returns true if (username, password) matches an existing node; false otherwise.
// Runtime O(n) - traversing list to authenticate
bool authenticate(User* head, const string& username, const string& password) {
    // TODO: implement
    User *temp = head;
    // traversal
    while (temp != nullptr) {
        // condition to test if username and password match.
        if(temp->username == username && temp->password == password) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

// Deletes the FIRST node (head) and updates head. No-op if list is empty.
// Return true if a node was deleted, false otherwise.
// Runtime: O(1) - CONSTANT time. No traversal required. 
bool removeFront(User*& head) {
    // TODO: implement
    if (head == nullptr) {
        return false; // Returns false since nothing to delete
    }
    User *temp = head;
    head = head->next; // makes head point to next node 
    delete temp; // delete temp "head"

    return true;
}

// Deletes the node with matching username (first match only).
// Return true if a node was found & deleted; false if not found.
// runtime O(n) traversing list. 
bool removeByUsername(User*& head, const string& username) {
    // TODO: implement
    if(head == nullptr) { // see if list not empty.
        return false;
    }
    if (head->username == username){ // if head pointer does point to the user being looked for.
        User *temp = head;
        head = head->next;
        delete temp;
        return true;
    }
    User *current = head;
    // traversing list and searching by username // since list would not be empty
    while (current->next != nullptr && current->next->username != username) {
            current = current->next;
    }
    if (current->next == nullptr) { //traversed entire list and did not find user to delete. so return false.
        return false; 
    }
    User *temp = current->next;
    current->next = current->next->next;
    delete temp; 
    return true;
    
}

// Deletes ALL nodes and sets head=nullptr. 
// O(n) - traversing to delete list. 
void clearList(User*& head) {
    // TODO: implement
    while(head != nullptr){ // will traverse each node until arrives at last node and break loop.
        User *temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr; // then sets head as nullptr;
}

// Returns number of nodes.
// O(n)-traverses and counts for eachs traversal. 
size_t size(User* head) {
    // TODO: implement
    size_t count = 0; // size_t is an unasigned int. its a data type. 
    User *current = head;
    while(current != nullptr) { // traverse while current does not equal nullptr
        count ++;
        current = current->next;
    }
    return count;
}

// Prints usernames in order, separated by " -> " then " -> NULL".
// Example: alice -> bob -> charlie -> NULL
// 0(n) - traverses list and prints users by Username. 
void printUsers(User* head) {
    // TODO: implement
    User *current = head;
    cout << "List: " ;

    while (current != nullptr) {
        cout << current->username << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}