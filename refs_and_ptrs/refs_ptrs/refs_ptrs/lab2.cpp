#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;

// Character class for the adventure game
class Character {
public:
    string name;
    int level;
    int experience;
    int health;

    // Constructor
    Character(string n, int l = 1, int exp = 0, int hp = 100) 
        : name(n), level(l), experience(exp), health(hp) {
        cout << "Resource aquired..." << endl;
    }

    // Display character information
    void displayInfo() const {
        cout << "\nCharacter: " << name << " | Level: " << level 
             << " | Experience: " << experience << " | Health: " << health << endl;
    }

    ~Character(){
        cout << "\nResource released..." << endl;
    }
};

// Node structure for linked list (inventory management)
struct Node {
    string itemName;  // The data
    Node* next;       // The pointer to the next node
    
    // Constructor for easier node creation
    Node(string item, Node* nextNode = nullptr) : itemName(item), next(nextNode) {
        cout << "\nResource aquired..." << endl; }
    
    ~Node() {
        cout << "\nResource released..." << endl; }

};

// ========================================
// STEP 1: Function Parameter Passing with References
// ========================================

// TODO: Implement levelUp function
// This function should take a Character reference and:
// - Add 100 to experience
// - Increment level by 1
// - Display a level up message

void levelUp(Character& charRef) {
    // TODO: Implement function body
    charRef.experience += 100;
    charRef.level++;
    cout << "Level up! New level: " << charRef.level << endl;
    // Hint: Use reference parameter to avoid copying the Character object
}

// TODO: Implement healCharacter function
// This function should take a Character reference and healing amount:
// - Add healing amount to health
// - Ensure health doesn't exceed a maximum (e.g., 100)
// - Display healing message
void healCharacter(Character& charRef, int healing) {
    //cout << "Healing..." << endl;
    charRef.health += healing;
    if (charRef.health >= 100){
        charRef.health = 100;
        cout << "Full health!" << endl;
    }
    else { cout << "Current health: " << charRef.health << endl; }
}

// ========================================
// STEP 2: Data Structure Navigation with Pointers
// ========================================

// TODO: Implement addItem function
// This function should add an item to the front of the linked list
// Parameters: Node*& head (reference to pointer), const string& item
void addItem(Node*& head, const string& item) {
    // TODO: Create new node with the item
    Node* newNode = new Node(item, head);

    // TODO: Set the new node's next pointer to current head
    newNode -> next = head;
    
    // TODO: Update head to point to new node
    head = newNode;
   
}

// TODO: Implement displayInventory function
// This function should traverse and display all items in the linked list
void displayInventory(Node*& head) {
    
    // TODO: Check if inventory is empty
    Node* temp = head;

    if (temp == nullptr){
        cout << "List is empty!" << endl;
        return;
    }
    
    int cnt = 1;
    // TODO: Traverse the linked list using a pointer
    while (temp != nullptr){
        cout << "Item " << cnt << " : " << temp->itemName << endl;      // TODO: Display each item name
        temp = temp -> next;                                            // Update pointer
        cnt++;
    }
    cout << endl;
    // Hint: Use a while loop with current->next
}

// TODO: Implement removeItem function
// This function should remove the first occurrence of an item from the list
// Return true if item was found and removed, false otherwise
bool removeItem(Node*& head, const string& item) {
    
    // TODO: Handle empty list case
    if (head == nullptr){
        cout << "Empty list!" << endl;
        return false;
    }

    Node* temp = head;
    // TODO: Handle case where first item matches
    if (head -> itemName == item){
        cout << "First item..." << endl;
              // Store the current head node in a temporary variable
        head = head-> next;     // Move the head pointer to the next node

        delete(temp);           // Delete the temporary node
        temp->next = nullptr;

        return true;
    }
    
    Node* second_to_last = head;
    // TODO: Handle case where last item matches
    while (second_to_last -> next -> next != nullptr){ // TODO: Traverse list to find the second-to-last node
        second_to_last = second_to_last-> next;        // TODO: Update pointers to remove node
    }

    if (second_to_last->itemName == item) {            // TODO: Handle case where item matches
        cout << "Last..." << endl;
        delete(second_to_last);                        // TODO: Delete the removed node
        second_to_last->next = nullptr;                     
        return true;
    }
    /*else {
        //delete(second_to_last);
        //second_to_last->next = nullptr;
        return false;                               // TODO: Return appropriate boolean value
    }*/

    // TODO: Handle case where item matches (base case)

    Node* curr = head;
    Node* target = curr->next;

    // Traverse the list to reach before the target node
    while (curr-> next != nullptr){
        if (curr -> next -> itemName == item){
            //Node* target = curr->next;
            curr -> next = curr->next->next;
            
            //delete(target);
            //target-> next = nullptr;
            
            return true;
        }
        curr = curr->next;      // Update pointer
    }

    delete(curr);
    curr->next = nullptr;

    return false;       // If item not found

}

// ========================================
// STEP 3: Efficient Memory Usage - Dynamic Allocation
// ========================================

// TODO: Implement createScoreArray function
// This function should dynamically allocate an array of integers
// Parameters: int initialSize
// Return: pointer to the allocated array
 // Hint: int* scores = new int[initialSize];

int* createScoreArray(int initialSize) {

    if (initialSize <= 0 ){
        return nullptr;
    }

    int* scores = new int[initialSize];     // TODO: Allocate array using new
     
    // TODO: Initialize all elements to 0
    for (int i = 0; i < initialSize; i++){
        *(scores + i) = 0;
    }
  
    return scores;      // TODO: Return pointer to array
}

// TODO: Implement displayScores function
// This function should display all scores in the array
// Parameters: int* scores, int size
void displayScores(int* scores, int size) {

    // TODO: Check if scores pointer is valid
    if (scores == nullptr) {
        cout << "Invalid pointer" << endl;
        return;
    }
    
    // TODO: Loop through array and display each score
    for (int i = 0; i < size; i++){
        cout << "Score " << i + 1 << " : " << *(scores + i) << endl;
    }
}

// TODO: Implement updateScore function
// This function should safely update a score at given index
// Parameters: int* scores, int size, int index, int newScore
// Return: true if update successful, false if invalid index

bool updateScore(int* scores, int size, int index, int newScore) {

    // TODO: Validate parameters (scores not null, valid index)
    if (scores == nullptr) {
        cout << "Invalid pointer" << endl;
        return false;
    } else if (index < 0 || index >= size){
        cout << "Out of range" << endl;
        return false;
    } else{
        *(scores + index) = newScore;      // TODO: Update score at index
        cout << "Updated score[" << index << "] = " << newScore << endl;
        return true;                       // TODO: Return success/failure status
    }
}

// ========================================
// STEP 4: Safety and Error Prevention
// ========================================

// TODO: Implement safeDeleteArray function
// This function should safely delete a dynamically allocated array

void safeDeleteArray(int*& scores) {
    
    // TODO: Check if pointer is not null
    if (scores != nullptr) {
        cout << "Deleting..." << endl;
        delete[] scores;        // TODO: Delete the array using delete[]
        scores = nullptr;       // TODO: Set pointer to nullptr (passed by reference)
        cout << "Score array deleted safely." << endl;

    } else { 
       cout << "Array already null, no deletion needed." << endl; }
    cout << endl;
}

// TODO: Implement clearInventory function
// This function should safely delete all nodes in the linked list
void clearInventory(Node*& head) {
    cout << "Clearing inventory..." << endl;
    
    Node* temp; // TODO: Create temporary pointer
    int itemCount = 0;
    
    // TODO: Loop through list
    while (head != nullptr){
        temp = head;        // TODO: Store current node in temp
        head = head->next;  // TODO: Move to next node
        delete temp;        // TODO: Delete temp node
        //temp->next = nullptr;       // TODO: Set head to nullptr when done
        itemCount++;
    }
    cout << "Inventory cleared. " << itemCount << " items deleted." << endl;
}

// Additional utility function for demonstration
int countInventoryItems(Node* head) {
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}


// ========================================
// MAIN FUNCTION - Testing Ground
// ========================================

int main() {
    cout << "=== Adventure Game Memory Management System ===" << endl;
    
    // Test Step 1: Function Parameter Passing with References
    cout << "\n--- Step 1: Character Management with References ---" << endl;
    Character hero("Aragorn", 1, 0, 80);
    hero.displayInfo();
    
    // TODO: Test levelUp function
    cout << "Leveling up character..." << endl;
    levelUp(hero);
    hero.displayInfo();
    
    // TODO: Test healCharacter function
    cout << "Healing character..." << endl;
    healCharacter(hero, 20);
    hero.displayInfo();
    
    // Test Step 2: Inventory Management with Linked List
    cout << "\n--- Step 2: Inventory Management with Pointers ---" << endl;
    Node* inventory = nullptr;  // Empty inventory initially
    
    // TODO: Test addItem function
    cout << "Adding items to inventory..." << endl;
    cout << endl;
    addItem(inventory, "Health Potion");
    addItem(inventory, "Magic Sword");
    addItem(inventory, "Shield");

    // TODO: Test displayInventory function
    cout << "\nCurrent inventory:" << endl;
    displayInventory(inventory);

    // Display number of items
    cout << "Number of items: " << countInventoryItems(inventory) << endl;
    cout << endl;
    // TODO: Test removeItem function
    cout << "Removing 'Health Potion' from inventory..." << endl;
    if (removeItem(inventory, "Health Potion")) {
         cout << "Item removed successfully!" << endl;
     } else {
         cout << "Item not found!" << endl;
     }
    displayInventory(inventory);

    // Display number of items
    cout << "Number of items: " << countInventoryItems(inventory) << endl;
    cout << endl;

    // Test Step 3: Dynamic Memory for Game Stats
    cout << "\n--- Step 3: Dynamic Score Management ---" << endl;
    const int numScores = 5;
    
    // TODO: Test createScoreArray function
    int* gameScores = createScoreArray(numScores);
    displayScores(gameScores, numScores);
    cout << endl;

    // TODO: Test updateScore function
    updateScore(gameScores, numScores, 0, 1500);
    updateScore(gameScores, numScores, 2, 2300);
    updateScore(gameScores, numScores, 4, 1800);
    
    // TODO: Test displayScores function
    cout << "\nGame scores:" << endl;
    displayScores(gameScores, numScores);

    // Test Step 4: Cleanup and Safety
    cout << "\n--- Step 4: Safe Memory Cleanup ---" << endl;
    
    // TODO: Test safeDeleteArray function
    safeDeleteArray(gameScores);
    
    // TODO: Test clearInventory function
    clearInventory(inventory);

    // Demonstrate that all pointers are now null
    cout << "\nFinal safety check:" << endl;
    cout << endl;
    cout << "gameScores pointer: " << (gameScores == nullptr ? "NULL" : "NOT NULL") << endl;
    cout << "inventory pointer: " << (inventory == nullptr ? "NULL" : "NOT NULL") << endl;

    cout << "\nAll memory cleaned up safely!" << endl;
    cout << "\n=== Adventure Game Demo Complete ===" << endl;
    cout << endl;

    return 0;
}

/*
IMPLEMENTATION CHECKLIST:
□ Step 1: levelUp function implemented
□ Step 1: healCharacter function implemented
□ Step 2: addItem function implemented
□ Step 2: displayInventory function implemented  
□ Step 2: removeItem function implemented
□ Step 3: createScoreArray function implemented
□ Step 3: displayScores function implemented
□ Step 3: updateScore function implemented
□ Step 4: safeDeleteArray function implemented
□ Step 4: clearInventory function implemented
□ All test calls in main() uncommented
□ Program compiles and runs without errors
□ No memory leaks (all new matched with delete)

SAFETY REMINDERS:
- Always check pointers for nullptr before dereferencing
- Match every 'new' with 'delete', every 'new[]' with 'delete[]'
- Set pointers to nullptr after deletion
- Use references for function parameters to avoid unnecessary copying
- Validate array indices before access
*/