/************************************************************
CMP2003 - Data Structures
LAB 8 - Searching and Hashing
------------------------------------------------------------
FULL SOLUTION - Q1 to Q7
Build & run:
    make run
or:
    g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// ##########################################################
// PART A - SEARCHING
// ##########################################################

// ----------------------------------------------------------
// Q1 - Sequential Search (10 pts)
// ----------------------------------------------------------
int seqSearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   for (int i = 0; i < length; i++) {
       comparisons++;
       if (list[i] == item) {
           return i;
       }
   }
   return -1;
}

// ----------------------------------------------------------
// Q2 - Binary Search (15 pts)
// ----------------------------------------------------------
int binarySearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   int first = 0;
   int last = length - 1;
   while (first <= last) {
       int mid = first + (last - first) / 2;
       comparisons++;
       if (list[mid] == item) {
           return mid;
       }
       else if (list[mid] > item) {
           last = mid - 1;
       }
       else {
           first = mid + 1;
       }
   }
   return -1;
}

// ----------------------------------------------------------
// Q3 - Interpolation Search (15 pts)
// ----------------------------------------------------------
int interpolationSearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   int low = 0;
   int high = length - 1;
   while (low <= high &&
          item >= list[low] &&
          item <= list[high]) {
       int pos;
       if (list[low] == list[high]) {
           pos = low;
       }
       else {
           pos = low + static_cast<int>(
               (static_cast<long long>(item) - list[low]) *
               (high - low) /
               (static_cast<long long>(list[high]) - list[low])
           );
       }
       comparisons++;
       if (list[pos] == item) {
           return pos;
       }
       else if (list[pos] < item) {
           low = pos + 1;
       }
       else {
           high = pos - 1;
       }
   }
   return -1;
}

// ##########################################################
// PART B - HASHING
// ##########################################################
const int EMPTY = -1;

// ==========================================================
// hashTable - Linear Probing
// ==========================================================
class hashTable {
public:
   hashTable(int size = 13);
   ~hashTable();
   hashTable(const hashTable&) = delete;
   hashTable& operator=(const hashTable&) = delete;
   int hashFunction(int key) const {
       return key % HTSize;
   }
   int size() const {
       return length;
   }
   bool isFull() const {
       return length == HTSize;
   }
   void print() const;
   void insert(int key);
   int search(int key) const;
protected:
   int HTSize;
   int length;
   int* table;
};

// ----------------------------------------------------------
// Constructor
// ----------------------------------------------------------
hashTable::hashTable(int size) {
   HTSize = (size > 0) ? size : 13;
   length = 0;
   table = new int[HTSize];
   for (int i = 0; i < HTSize; i++) {
       table[i] = EMPTY;
   }
}

// ----------------------------------------------------------
// Destructor
// ----------------------------------------------------------
hashTable::~hashTable() {
   delete[] table;
}

// ----------------------------------------------------------
// Print Hash Table
// ----------------------------------------------------------
void hashTable::print() const {
   for (int i = 0; i < HTSize; i++) {
       cout << "[" << i << "] ";
       if (table[i] == EMPTY) {
           cout << "-";
       }
       else {
           cout << table[i];
       }
       cout << "   ";
   }
   cout << endl;
}

// ----------------------------------------------------------
// Q4 - Insert with Linear Probing (20 pts)
// ----------------------------------------------------------
void hashTable::insert(int key) {
   // Check for duplicate keys before checking table capacity.
   // This ensures duplicate insertion leaves the table unchanged.
   int index = hashFunction(key);
   for (int i = 0; i < HTSize; i++) {
       if (table[index] == key) {
           cerr << "Error: Duplicate key" << endl;
           return;
       }
       if (table[index] == EMPTY) {
           break;
       }
       index = (index + 1) % HTSize;
   }
   // Check if table is full
   if (isFull()) {
       cerr << "Error: Hash table is full" << endl;
       return;
   }
   // Find empty position
   index = hashFunction(key);
   while (table[index] != EMPTY) {
       index = (index + 1) % HTSize;
   }
   // Insert key
   table[index] = key;
   length++;
}

// ----------------------------------------------------------
// Q5 - Search with Linear Probing (15 pts)
// ----------------------------------------------------------
int hashTable::search(int key) const {
   int index = hashFunction(key);
   for (int i = 0; i < HTSize; i++) {
       if (table[index] == EMPTY) {
           return -1;
       }
       if (table[index] == key) {
           return index;
       }
       index = (index + 1) % HTSize;
   }
   return -1;
}

// ==========================================================
// chainHashTable - Chaining
// ==========================================================
struct nodeType {
   int info;
   nodeType* link;
};

class chainHashTable {
public:
   chainHashTable(int size = 7);
   ~chainHashTable();
   chainHashTable(const chainHashTable&) = delete;
   chainHashTable& operator=(const chainHashTable&) = delete;
   int hashFunction(int key) const {
       return key % HTSize;
   }
   int size() const {
       return length;
   }
   void print() const;
   void insert(int key);
   bool search(int key) const;
protected:
   int HTSize;
   int length;
   nodeType** table;
};

// ----------------------------------------------------------
// Constructor
// ----------------------------------------------------------
chainHashTable::chainHashTable(int size) {
   HTSize = (size > 0) ? size : 7;
   length = 0;
   table = new nodeType*[HTSize];
   for (int i = 0; i < HTSize; i++) {
       table[i] = nullptr;
   }
}

// ----------------------------------------------------------
// Destructor
// ----------------------------------------------------------
chainHashTable::~chainHashTable() {
   for (int i = 0; i < HTSize; i++) {
       nodeType* current = table[i];
       while (current != nullptr) {
           nodeType* temp = current;
           current = current->link;
           delete temp;
       }
   }
   delete[] table;
}

// ----------------------------------------------------------
// Print Chaining Hash Table
// ----------------------------------------------------------
void chainHashTable::print() const {
   for (int i = 0; i < HTSize; i++) {
       cout << "[" << i << "]: ";
       for (nodeType* p = table[i]; p != nullptr; p = p->link) {
           cout << p->info << " -> ";
       }
       cout << "nullptr" << endl;
   }
}

// ----------------------------------------------------------
// Q6 - Insert with Chaining (15 pts)
// ----------------------------------------------------------
void chainHashTable::insert(int key) {
   int index = hashFunction(key);
   nodeType* current = table[index];
   // Check duplicate keys
   while (current != nullptr) {
       if (current->info == key) {
           cerr << "Error: Duplicate key" << endl;
           return;
       }
       current = current->link;
   }
   // Create new node
   nodeType* newNode = new nodeType;
   newNode->info = key;
   // Insert at front
   newNode->link = table[index];
   table[index] = newNode;
   // Update size
   length++;
}

// ----------------------------------------------------------
// Q7 - Search with Chaining (10 pts)
// ----------------------------------------------------------
bool chainHashTable::search(int key) const {
   int index = hashFunction(key);
   nodeType* current = table[index];
   while (current != nullptr) {
       if (current->info == key) {
           return true;
       }
       current = current->link;
   }
   return false;
}

// ==========================================================
// EXAMPLE MAIN
// ==========================================================
#ifndef AUTOGRADING
int main() {
   cout << "=== Q1-Q3: searching a sorted list of 1000 numbers ===" << endl;
   const int N = 1000;
   int list[N];
   for (int i = 0; i < N; i++) {
       list[i] = 3 * i;
   }
   int targets[] = {2997, 1500, 1501};
   for (int item : targets) {
       cout << "search " << item << ":" << endl;
       int c = 0;
       try {
           int idx = seqSearch(list, N, item, c);
           cout << "  sequential    -> index "
<< idx << ", "
<< c << " comparisons" << endl;
       }
       catch (const exception& e) {
           cout << "  " << e.what() << endl;
       }
       try {
           int idx = binarySearch(list, N, item, c);
           cout << "  binary        -> index "
<< idx << ", "
<< c << " comparisons" << endl;
       }
       catch (const exception& e) {
           cout << "  " << e.what() << endl;
       }
       try {
           int idx = interpolationSearch(list, N, item, c);
           cout << "  interpolation -> index "
<< idx << ", "
<< c << " comparisons" << endl;
       }
       catch (const exception& e) {
           cout << "  " << e.what() << endl;
       }
   }

   cout << "\n=== Q4-Q5: linear probing (HTSize = 13) ===" << endl;
   try {
       hashTable ht(13);
       int keys[] = {18, 41, 22, 44, 59, 32, 31, 73};
       for (int k : keys) {
           ht.insert(k);
           cout << "insert " << k
<< " (hash " << ht.hashFunction(k)
<< ")" << endl;
       }
       ht.print();
       cout << "search 31 -> index "
<< ht.search(31) << endl;
       cout << "search 99 -> index "
<< ht.search(99) << endl;
   }
   catch (const exception& e) {
       cout << e.what() << endl;
   }

   cout << "\n=== Q6-Q7: chaining (HTSize = 7) ===" << endl;
   try {
       chainHashTable ch(7);
       int keys[] = {50, 700, 76, 85, 92, 73, 101};
       for (int k : keys) {
           ch.insert(k);
       }
       ch.print();
       cout << "search 85 -> "
<< (ch.search(85) ? "true" : "false")
<< endl;
       cout << "search 99 -> "
<< (ch.search(99) ? "true" : "false")
<< endl;
   }
   catch (const exception& e) {
       cout << e.what() << endl;
   }

   cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
   return 0;
}
#endif
