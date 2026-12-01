#include <iostream>

 #include <cassert>

 #include <stdexcept>

 using namespace std;
 
// ==========================================================

 // NODE

 // ==========================================================

 template <class Type>

 struct nodeType {

     Type info;

     nodeType<Type>* link;

 };
 
// ==========================================================

 // CLASS

 // ==========================================================

 template <class Type>

 class linkedListType {

 public:

     linkedListType();

     linkedListType(const linkedListType<Type>& otherList);

     ~linkedListType();
 
    void initializeList();

     bool isEmptyList() const;

     int length() const;

     void print() const;

     void destroyList();

     Type front() const;

     Type back() const;

     bool search(const Type& searchItem) const;

     void deleteNode(const Type& deleteItem);
 
    void insertFirst(const Type& newItem);

     void insertLast(const Type& newItem);

     void insertAt(int index, const Type& newItem);

     void removeAt(int index);

     int removeAll(const Type& item);
 
    const linkedListType<Type>& operator=(

         const linkedListType<Type>& otherList);
 
    void reverse();
 
protected:

     void copyList(const linkedListType<Type>& otherList);
 
    int count;

     nodeType<Type>* first;

     nodeType<Type>* last;

 };
 
// ==========================================================

 // CONSTRUCTOR

 // ==========================================================

 template <class Type>

 linkedListType<Type>::linkedListType() {

     first = nullptr;

     last = nullptr;

     count = 0;

 }
 
// ==========================================================

 // COPY CONSTRUCTOR

 // ==========================================================

 template <class Type>

 linkedListType<Type>::linkedListType(

     const linkedListType<Type>& otherList) {
 
    first = nullptr;

     last = nullptr;

     count = 0;
 
    copyList(otherList);

 }
 
// ==========================================================

 // DESTRUCTOR

 // ==========================================================

 template <class Type>

 linkedListType<Type>::~linkedListType() {

     destroyList();

 }
 
// ==========================================================

 // INITIALIZE LIST

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::initializeList() {

     destroyList();

 }
 
// ==========================================================

 // IS EMPTY

 // ==========================================================

 template <class Type>

 bool linkedListType<Type>::isEmptyList() const {

     return first == nullptr;

 }
 
// ==========================================================

 // LENGTH

 // ==========================================================

 template <class Type>

 int linkedListType<Type>::length() const {

     return count;

 }
 
// ==========================================================

 // PRINT

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::print() const {

     nodeType<Type>* current = first;
 
    while (current != nullptr) {

         cout << current->info << " ";

         current = current->link;

     }

 }
 
// ==========================================================

 // DESTROY LIST

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::destroyList() {

     while (first != nullptr) {

         nodeType<Type>* temp = first;

         first = first->link;

         delete temp;

     }
 
    last = nullptr;

     count = 0;

 }
 
// ==========================================================

 // FRONT

 // ==========================================================

 template <class Type>

 Type linkedListType<Type>::front() const {

     assert(first != nullptr);

     return first->info;

 }
 
// ==========================================================

 // BACK

 // ==========================================================

 template <class Type>

 Type linkedListType<Type>::back() const {

     assert(last != nullptr);

     return last->info;

 }
 
// ==========================================================

 // SEARCH

 // ==========================================================

 template <class Type>

 bool linkedListType<Type>::search(

     const Type& searchItem) const {
 
    nodeType<Type>* current = first;
 
    while (current != nullptr) {

         if (current->info == searchItem) {

             return true;

         }
 
        current = current->link;

     }
 
    return false;

 }
 
// ==========================================================

 // DELETE NODE

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::deleteNode(

     const Type& deleteItem) {
 
    if (first == nullptr) {

         cerr << "Cannot delete from an empty list." << endl;

         return;

     }
 
    if (first->info == deleteItem) {

         nodeType<Type>* temp = first;
 
        first = first->link;
 
        if (first == nullptr) {

             last = nullptr;

         }
 
        delete temp;

         count--;

         return;

     }
 
    nodeType<Type>* previous = first;

     nodeType<Type>* current = first->link;
 
    while (current != nullptr &&

            !(current->info == deleteItem)) {
 
        previous = current;

         current = current->link;

     }
 
    if (current == nullptr) {

         cerr << "The item is not in the list." << endl;

         return;

     }
 
    previous->link = current->link;
 
    if (current == last) {

         last = previous;

     }
 
    delete current;

     count--;

 }
 
// ==========================================================

 // TASK 1A - INSERT FIRST

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::insertFirst(

     const Type& newItem) {
 
    nodeType<Type>* newNode = new nodeType<Type>;
 
    newNode->info = newItem;

     newNode->link = first;
 
    first = newNode;
 
    if (last == nullptr) {

         last = newNode;

     }
 
    count++;

 }
 
// ==========================================================

 // TASK 1B - INSERT LAST

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::insertLast(

     const Type& newItem) {
 
    nodeType<Type>* newNode = new nodeType<Type>;
 
    newNode->info = newItem;

     newNode->link = nullptr;
 
    if (first == nullptr) {

         first = newNode;

         last = newNode;

     }

     else {

         last->link = newNode;

         last = newNode;

     }
 
    count++;

 }
 
// ==========================================================

 // TASK 2 - INSERT AT

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::insertAt(

     int index, const Type& newItem) {
 
    if (index < 0 || index > count) {

         cerr << "Invalid index." << endl;

         return;

     }
 
    if (index == 0) {

         insertFirst(newItem);

         return;

     }
 
    if (index == count) {

         insertLast(newItem);

         return;

     }
 
    nodeType<Type>* current = first;
 
    for (int i = 0; i < index - 1; i++) {

         current = current->link;

     }
 
    nodeType<Type>* newNode = new nodeType<Type>;
 
    newNode->info = newItem;

     newNode->link = current->link;
 
    current->link = newNode;
 
    count++;

 }
 
// ==========================================================

 // TASK 3 - REMOVE AT

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::removeAt(int index) {
 
    if (index < 0 || index >= count) {

         cerr << "Invalid index." << endl;

         return;

     }
 
    nodeType<Type>* temp;
 
    if (index == 0) {

         temp = first;

         first = first->link;
 
        if (first == nullptr) {

             last = nullptr;

         }
 
        delete temp;

         count--;

         return;

     }
 
    nodeType<Type>* current = first;
 
    for (int i = 0; i < index - 1; i++) {

         current = current->link;

     }
 
    temp = current->link;
 
    current->link = temp->link;
 
    if (temp == last) {

         last = current;

     }
 
    delete temp;

     count--;

 }
 
// ==========================================================

 // TASK 4 - REMOVE ALL

 // ==========================================================

 template <class Type>

 int linkedListType<Type>::removeAll(

     const Type& item) {
 
    int removed = 0;
 
    while (first != nullptr &&

            first->info == item) {
 
        nodeType<Type>* temp = first;
 
        first = first->link;
 
        delete temp;
 
        count--;

         removed++;

     }
 
    if (first == nullptr) {

         last = nullptr;

         return removed;

     }
 
    nodeType<Type>* previous = first;
 
    while (previous->link != nullptr) {
 
        if (previous->link->info == item) {
 
            nodeType<Type>* temp = previous->link;
 
            previous->link = temp->link;
 
            if (temp == last) {

                 last = previous;

             }
 
            delete temp;
 
            count--;

             removed++;

         }

         else {

             previous = previous->link;

         }

     }
 
    return removed;

 }
 
// ==========================================================

 // TASK 5A - COPY LIST

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::copyList(

     const linkedListType<Type>& otherList) {
 
    nodeType<Type>* current = otherList.first;
 
    while (current != nullptr) {
 
        insertLast(current->info);
 
        current = current->link;

     }

 }
 
// ==========================================================

 // TASK 5B - ASSIGNMENT OPERATOR

 // ==========================================================

 template <class Type>

 const linkedListType<Type>&

 linkedListType<Type>::operator=(

     const linkedListType<Type>& otherList) {
 
    if (this != &otherList) {
 
        destroyList();
 
        copyList(otherList);

     }
 
    return *this;

 }
 
// ==========================================================

 // TASK 6 - REVERSE

 // ==========================================================

 template <class Type>

 void linkedListType<Type>::reverse() {
 
    nodeType<Type>* previous = nullptr;

     nodeType<Type>* current = first;

     nodeType<Type>* next = nullptr;
 
    last = first;
 
    while (current != nullptr) {
 
        next = current->link;
 
        current->link = previous;
 
        previous = current;
 
        current = next;

     }
 
    first = previous;

 }
 
// ==========================================================

 // MAIN PROGRAM

 // ==========================================================

 #ifndef AUTOGRADING
 
template <class Type>

 void show(

     const char* label,

     const linkedListType<Type>& list) {
 
    cout << label << "{ ";
 
    list.print();
 
    cout << "} (size " << list.length() << ")" << endl;

 }
 
int main() {
 
    // TASK 1

     cout << "=== Task 1: insertFirst / insertLast ==="
<< endl;
 
    linkedListType<int> z;
 
    z.insertLast(20);

     z.insertLast(30);

     z.insertFirst(10);
 
    show("Result: ", z);
 
    cout << "Front: " << z.front() << endl;

     cout << "Back: " << z.back() << endl;
 
 
    // TASK 2

     cout << "\n=== Task 2: insertAt ===" << endl;
 
    linkedListType<int> a;
 
    a.insertLast(10);

     a.insertLast(20);

     a.insertLast(30);
 
    a.insertAt(1, 99);
 
    show("Result: ", a);
 
 
    // TASK 3

     cout << "\n=== Task 3: removeAt ===" << endl;
 
    linkedListType<int> b;
 
    b.insertLast(10);

     b.insertLast(20);

     b.insertLast(30);

     b.insertLast(40);
 
    b.removeAt(1);
 
    show("Result: ", b);
 
 
    // TASK 4

     cout << "\n=== Task 4: removeAll ===" << endl;
 
    linkedListType<int> c;
 
    c.insertLast(7);

     c.insertLast(5);

     c.insertLast(7);

     c.insertLast(7);

     c.insertLast(3);

     c.insertLast(7);
 
    int removed = c.removeAll(7);
 
    show("Result: ", c);
 
    cout << "Removed: " << removed << endl;
 
 
    // TASK 5

     cout << "\n=== Task 5: Deep Copy ===" << endl;
 
    linkedListType<int> original;
 
    original.insertLast(1);

     original.insertLast(2);

     original.insertLast(3);
 
    linkedListType<int> copy1(original);
 
    linkedListType<int> copy2;
 
    copy2 = original;
 
    copy1.insertLast(4);

     copy2.insertFirst(0);
 
    original = original;
 
    show("Original: ", original);

     show("Copy 1: ", copy1);

     show("Copy 2: ", copy2);
 
 
    // TASK 6

     cout << "\n=== Task 6: Reverse ===" << endl;
 
    linkedListType<int> d;
 
    d.insertLast(1);

     d.insertLast(2);

     d.insertLast(3);

     d.insertLast(4);

     d.insertLast(5);
 
    show("Before: ", d);
 
    d.reverse();
 
    show("After: ", d);
 
    cout << "Front: " << d.front() << endl;

     cout << "Back: " << d.back() << endl;
 
    cout << "\n=== DONE ===" << endl;
 
    return 0;

 }
 
#endif
