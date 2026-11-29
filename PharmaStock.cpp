// PharmaStock - CS2003 Capstone Project (console application)
// Modules used:
//   Linear        : Dynamic Array (medicines), Circular Queue (normal orders)
//   Hierarchical  : Min-Heap Priority Queue (priority orders)
//   Graph         : Adjacency Matrix, BFS, DFS, Dijkstra (delivery routes)
//   Data/Efficiency: Linear Search, Binary Search (recursive), Bubble/Insertion/Merge Sort
//                    (recursive merge sort) and a sorting benchmark
#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <cstdlib>
using namespace std;

const int MAX_QUEUE = 100;
const int LOCATIONS = 5;
const int INF = 1000000;

struct Medicine {
    int id;
    string name;
    int quantity;
    double price;
};

struct Order {
    int orderId;
    string customer;
    string medicineName;
    int quantity;
    int branch;    // delivery location (0-4)
    int priority;  // 1 = emergency, 2 = high, 3 = medium (normal queue orders use 4)
};

// ---------- safe input helpers ----------
int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a whole number.\n";
    }
}

double readDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number.\n";
    }
}

string readText(const string &prompt) {
    string text;
    cout << prompt;
    cin >> ws;
    if (!getline(cin, text)) exit(0);
    return text;
}

// ===================================================================
// MODULE 1: Dynamic Array of medicines
// ===================================================================
class MedicineList {
private:
    Medicine *items;
    int count;
    int capacity;

    void grow() {                       // double the capacity when full
        int newCapacity = capacity * 2;
        Medicine *newItems = new Medicine[newCapacity];
        for (int i = 0; i < count; i++) newItems[i] = items[i];
        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }

    // RECURSIVE binary search on a list sorted by ID. O(log n)
    int binarySearchRec(int id, int low, int high) const {
        if (low > high) return -1;
        int mid = (low + high) / 2;
        if (items[mid].id == id) return mid;
        if (items[mid].id < id) return binarySearchRec(id, mid + 1, high);
        return binarySearchRec(id, low, mid - 1);
    }

    void printMedicine(int i) const {
        cout << "Found: " << items[i].name << " | Quantity: " << items[i].quantity
             << " | Price: " << items[i].price << endl;
    }

public:
    MedicineList() {
        capacity = 5;
        count = 0;
        items = new Medicine[capacity];
    }
    ~MedicineList() { delete[] items; }

    void addMedicine(int id, string name, int quantity, double price) {
        if (count == capacity) grow();
        items[count].id = id;
        items[count].name = name;
        items[count].quantity = quantity;
        items[count].price = price;
        count++;
        cout << "Medicine added successfully.\n";
    }

    void display() const {
        if (count == 0) {
            cout << "No medicines are stored.\n";
            return;
        }
        cout << "\n" << left << setw(8) << "ID" << setw(20) << "Name"
             << setw(10) << "Quantity" << "Price\n";
        for (int i = 0; i < count; i++) {
            cout << left << setw(8) << items[i].id << setw(20) << items[i].name
                 << setw(10) << items[i].quantity << items[i].price << endl;
        }
    }

    // Linear search by ID. O(n), works on unsorted data.
    int linearSearch(int id) const {
        for (int i = 0; i < count; i++)
            if (items[i].id == id) return i;
        return -1;
    }

    int findByName(const string &name) const {
        for (int i = 0; i < count; i++)
            if (items[i].name == name) return i;
        return -1;
    }

    void searchLinear(int id) const {
        int index = linearSearch(id);
        if (index == -1) cout << "Medicine not found.\n";
        else printMedicine(index);
    }

    // Binary search needs sorted data, so sort by ID first (insertion sort).
    void searchBinary(int id) {
        insertionSortById();
        cout << "(list sorted by ID first)\n";
        int index = binarySearchRec(id, 0, count - 1);
        if (index == -1) cout << "Medicine not found.\n";
        else printMedicine(index);
    }

    void insertionSortById() {          // O(n^2)
        for (int i = 1; i < count; i++) {
            Medicine key = items[i];
            int j = i - 1;
            while (j >= 0 && items[j].id > key.id) {
                items[j + 1] = items[j];
                j--;
            }
            items[j + 1] = key;
        }
    }

    void bubbleSortByName() {           // O(n^2)
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (items[j].name > items[j + 1].name) {
                    Medicine temp = items[j];
                    items[j] = items[j + 1];
                    items[j + 1] = temp;
                }
            }
        }
        cout << "Medicines sorted by name using Bubble Sort.\n";
    }

    void restock(int id, int amount) {
        int index = linearSearch(id);
        if (index == -1) {
            cout << "Medicine not found.\n";
        } else {
            items[index].quantity += amount;
            cout << items[index].name << " restocked. New quantity: "
                 << items[index].quantity << endl;
        }
    }

    // Returns true if the stock was reduced.
    bool reduceStock(const string &name, int amount) {
        int index = findByName(name);
        if (index == -1) {
            cout << "Medicine name not found.\n";
            return false;
        }
        if (items[index].quantity < amount) {
            cout << "Not enough stock. Available: " << items[index].quantity << endl;
            return false;
        }
        items[index].quantity -= amount;
        cout << "Stock updated. Remaining " << name << ": " << items[index].quantity << endl;
        return true;
    }
};

// ===================================================================
// MODULE 1: Circular Queue - normal orders, first come first served
// ===================================================================
class OrderQueue {
private:
    Order orders[MAX_QUEUE];
    int frontIndex;
    int rearIndex;
    int orderCount;

public:
    OrderQueue() {
        frontIndex = 0;
        rearIndex = -1;
        orderCount = 0;
    }

    bool isEmpty() const { return orderCount == 0; }
    bool isFull() const { return orderCount == MAX_QUEUE; }

    void addOrder(Order order) {        // O(1)
        if (isFull()) {
            cout << "Order queue is full.\n";
            return;
        }
        rearIndex = (rearIndex + 1) % MAX_QUEUE;
        orders[rearIndex] = order;
        orderCount++;
        cout << "Order " << order.orderId << " added to the normal queue.\n";
    }

    bool removeOrder(Order &order) {    // O(1)
        if (isEmpty()) return false;
        order = orders[frontIndex];
        frontIndex = (frontIndex + 1) % MAX_QUEUE;
        orderCount--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "No waiting normal orders.\n";
            return;
        }
        cout << "\nWaiting normal orders (first come, first served):\n";
        for (int i = 0; i < orderCount; i++) {
            int index = (frontIndex + i) % MAX_QUEUE;
            cout << "Order " << orders[index].orderId << " - " << orders[index].customer
                 << " - " << orders[index].medicineName << " x" << orders[index].quantity << endl;
        }
    }
};

// ===================================================================
// MODULE 2: Min-Heap Priority Queue - priority orders
// Smaller priority number first; if equal, smaller order id first.
// ===================================================================
class OrderMinHeap {
private:
    Order heap[MAX_QUEUE];
    int heapSize;

    bool comesBefore(const Order &a, const Order &b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.orderId < b.orderId;
    }

    void swapOrders(Order &a, Order &b) {
        Order temp = a;
        a = b;
        b = temp;
    }

public:
    OrderMinHeap() { heapSize = 0; }

    bool isEmpty() const { return heapSize == 0; }

    void insert(Order order) {          // O(log n)
        if (heapSize == MAX_QUEUE) {
            cout << "Priority queue is full.\n";
            return;
        }
        int index = heapSize;
        heap[heapSize] = order;
        heapSize++;
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!comesBefore(heap[index], heap[parent])) break;
            swapOrders(heap[parent], heap[index]);
            index = parent;
        }
        cout << "Order " << order.orderId << " added to the priority heap.\n";
    }

    bool removeMostUrgent(Order &result) {   // O(log n)
        if (heapSize == 0) return false;
        result = heap[0];
        heapSize--;
        if (heapSize > 0) {
            heap[0] = heap[heapSize];
            int index = 0;
            while (true) {
                int left = 2 * index + 1;
                int right = 2 * index + 2;
                int best = index;
                if (left < heapSize && comesBefore(heap[left], heap[best])) best = left;
                if (right < heapSize && comesBefore(heap[right], heap[best])) best = right;
                if (best == index) break;
                swapOrders(heap[index], heap[best]);
                index = best;
            }
        }
        return true;
    }
};

// ===================================================================
// MODULE 3: Graph (adjacency matrix) - pharmacy branches and roads
// ===================================================================
class PharmacyGraph {
private:
    string names[LOCATIONS];
    int matrix[LOCATIONS][LOCATIONS];

    // Dijkstra core: fills distance[] and previous[] from the start location. O(V^2)
    void runDijkstra(int start, int distance[], int previous[]) const {
        bool visited[LOCATIONS] = {false};
        for (int i = 0; i < LOCATIONS; i++) {
            distance[i] = INF;
            previous[i] = -1;
        }
        distance[start] = 0;
        for (int step = 0; step < LOCATIONS; step++) {
            int current = -1;
            for (int i = 0; i < LOCATIONS; i++)
                if (!visited[i] && distance[i] < INF &&
                    (current == -1 || distance[i] < distance[current]))
                    current = i;
            if (current == -1) break;
            visited[current] = true;
            for (int next = 0; next < LOCATIONS; next++) {
                if (matrix[current][next] > 0 && !visited[next] &&
                    distance[current] + matrix[current][next] < distance[next]) {
                    distance[next] = distance[current] + matrix[current][next];
                    previous[next] = current;
                }
            }
        }
    }

    // RECURSIVE: prints the path by going back through previous[] first.
    void printPath(const int previous[], int node) const {
        if (previous[node] != -1) {
            printPath(previous, previous[node]);
            cout << " -> ";
        }
        cout << names[node];
    }

    void DFSVisit(int current, bool visited[]) const {    // recursive
        visited[current] = true;
        cout << names[current] << "  ";
        for (int i = 0; i < LOCATIONS; i++)
            if (matrix[current][i] > 0 && !visited[i]) DFSVisit(i, visited);
    }

public:
    PharmacyGraph() {
        names[0] = "Main Pharmacy";
        names[1] = "North Branch";
        names[2] = "South Branch";
        names[3] = "Central Store";
        names[4] = "East Branch";
        for (int i = 0; i < LOCATIONS; i++)
            for (int j = 0; j < LOCATIONS; j++) matrix[i][j] = 0;
        // Example road distances (kilometres).
        addRoad(0, 1, 4);
        addRoad(0, 2, 2);
        addRoad(1, 2, 1);
        addRoad(1, 3, 5);
        addRoad(2, 3, 8);
        addRoad(2, 4, 10);
        addRoad(3, 4, 2);
    }

    void addRoad(int a, int b, int distance) {
        matrix[a][b] = distance;
        matrix[b][a] = distance;
    }

    void showLocations() const {
        cout << "\nPharmacy locations:\n";
        for (int i = 0; i < LOCATIONS; i++) cout << i << " - " << names[i] << endl;
    }

    void displayMatrix() const {
        cout << "\nRoad distance matrix (0 means no direct road):\n\t";
        for (int i = 0; i < LOCATIONS; i++) cout << i << "\t";
        cout << endl;
        for (int i = 0; i < LOCATIONS; i++) {
            cout << i << "\t";
            for (int j = 0; j < LOCATIONS; j++) cout << matrix[i][j] << "\t";
            cout << endl;
        }
    }

    void BFS(int start) const {         // uses a simple array queue. O(V^2) with a matrix
        bool visited[LOCATIONS] = {false};
        int queue[LOCATIONS];
        int front = 0, rear = 0;
        visited[start] = true;
        queue[rear++] = start;
        cout << "BFS visit order: ";
        while (front < rear) {
            int current = queue[front++];
            cout << names[current] << "  ";
            for (int i = 0; i < LOCATIONS; i++) {
                if (matrix[current][i] > 0 && !visited[i]) {
                    visited[i] = true;
                    queue[rear++] = i;
                }
            }
        }
        cout << endl;
    }

    void DFS(int start) const {
        bool visited[LOCATIONS] = {false};
        cout << "DFS visit order: ";
        DFSVisit(start, visited);
        cout << endl;
    }

    // Shortest distance AND path from start to every location.
    void dijkstra(int start) const {
        int distance[LOCATIONS], previous[LOCATIONS];
        runDijkstra(start, distance, previous);
        cout << "Shortest routes from " << names[start] << ":\n";
        for (int i = 0; i < LOCATIONS; i++) {
            cout << "  ";
            if (distance[i] == INF) {
                cout << names[i] << ": not reachable\n";
            } else {
                printPath(previous, i);
                cout << "  (" << distance[i] << " km)\n";
            }
        }
    }

    // Delivery route for one order.
    void showRoute(int from, int to) const {
        int distance[LOCATIONS], previous[LOCATIONS];
        runDijkstra(from, distance, previous);
        if (distance[to] == INF) {
            cout << "No route available.\n";
        } else {
            printPath(previous, to);
            cout << "  (" << distance[to] << " km)\n";
        }
    }
};

// ===================================================================
// MODULE 4: Sorting benchmark on random integer arrays
// ===================================================================
void bubbleSortArray(int a[], int n) {                 // O(n^2)
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

void insertionSortArray(int a[], int n) {              // O(n^2)
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// RECURSIVE merge sort. O(n log n)
void mergeSortRec(int a[], int temp[], int low, int high) {
    if (low >= high) return;
    int mid = (low + high) / 2;
    mergeSortRec(a, temp, low, mid);
    mergeSortRec(a, temp, mid + 1, high);
    int i = low, j = mid + 1, k = low;
    while (i <= mid && j <= high) temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) temp[k++] = a[i++];
    while (j <= high) temp[k++] = a[j++];
    for (k = low; k <= high; k++) a[k] = temp[k];
}

void mergeSortArray(int a[], int n) {
    int *temp = new int[n];
    mergeSortRec(a, temp, 0, n - 1);
    delete[] temp;
}

bool isSorted(const int a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return false;
    return true;
}

// Times one sorting function on a copy of the data (milliseconds).
double timeSort(void (*sortFunction)(int[], int), const int original[], int n) {
    int *copy = new int[n];
    for (int i = 0; i < n; i++) copy[i] = original[i];
    auto start = chrono::steady_clock::now();
    sortFunction(copy, n);
    auto end = chrono::steady_clock::now();
    if (!isSorted(copy, n)) cout << "  (warning: result was not sorted)\n";
    delete[] copy;
    return chrono::duration<double, milli>(end - start).count();
}

void runBenchmark() {
    int sizes[3] = {1000, 5000, 20000};
    srand(42);
    cout << "\nSorting benchmark on random numbers (time in milliseconds)\n";
    cout << left << setw(10) << "Size" << setw(12) << "Bubble"
         << setw(12) << "Insertion" << setw(12) << "Merge" << endl;
    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        int *data = new int[n];
        for (int i = 0; i < n; i++) data[i] = rand() % 100000;
        cout << left << fixed << setprecision(3) << setw(10) << n
             << setw(12) << timeSort(bubbleSortArray, data, n)
             << setw(12) << timeSort(insertionSortArray, data, n)
             << setw(12) << timeSort(mergeSortArray, data, n) << endl;
        delete[] data;
    }
    cout << "Bubble and insertion sort are O(n^2); merge sort is O(n log n).\n";
    cout << defaultfloat << setprecision(6);   // restore normal number printing
}

// ===================================================================
// Menu and main
// ===================================================================
void showMainMenu() {
    cout << "\n========== PHARMASTOCK ==========" << endl;
    cout << " 1. Add medicine" << endl;
    cout << " 2. View all medicines" << endl;
    cout << " 3. Restock medicine" << endl;
    cout << " 4. Search medicine by ID (linear search)" << endl;
    cout << " 5. Search medicine by ID (binary search, recursive)" << endl;
    cout << " 6. Sort medicines by name (bubble sort)" << endl;
    cout << " 7. Add normal order (queue)" << endl;
    cout << " 8. Add priority order (min-heap)" << endl;
    cout << " 9. View waiting normal orders" << endl;
    cout << "10. Process next order (priority first, then normal)" << endl;
    cout << "11. Pharmacy location graph (matrix, BFS, DFS, Dijkstra)" << endl;
    cout << "12. Sorting benchmark" << endl;
    cout << " 0. Exit" << endl;
}

// Reads the order details. Returns false if the order is not valid.
bool readOrder(Order &order, int id, bool askPriority, const MedicineList &medicines,
               const PharmacyGraph &graph) {
    order.orderId = id;
    order.customer = readText("Enter customer name: ");
    order.medicineName = readText("Enter medicine name: ");
    if (medicines.findByName(order.medicineName) == -1) {
        cout << "That medicine is not in stock list. Order cancelled.\n";
        return false;
    }
    order.quantity = readInt("Enter quantity: ");
    if (order.quantity <= 0) {
        cout << "Quantity must be at least 1.\n";
        return false;
    }
    graph.showLocations();
    order.branch = readInt("Delivery location number (0-4): ");
    if (order.branch < 0 || order.branch >= LOCATIONS) {
        cout << "Invalid location number.\n";
        return false;
    }
    if (askPriority) {
        order.priority = readInt("Priority (1=Emergency, 2=High, 3=Medium): ");
        if (order.priority < 1 || order.priority > 3) {
            cout << "Invalid priority. Use 1, 2, or 3.\n";
            return false;
        }
    } else {
        order.priority = 4;
    }
    return true;
}

int main() {
    MedicineList medicines;
    OrderQueue customerQueue;
    OrderMinHeap priorityOrders;
    PharmacyGraph graph;
    int choice;
    int nextOrderId = 1;

    // Starter records make the system easy to demonstrate immediately.
    medicines.addMedicine(103, "Augmentin", 20, 120.0);
    medicines.addMedicine(101, "Panadol", 50, 25.0);
    medicines.addMedicine(102, "Brufen", 30, 40.0);

    do {
        showMainMenu();
        choice = readInt("Choose an option: ");

        if (choice == 1) {
            Medicine medicine;
            medicine.id = readInt("Enter medicine ID: ");
            medicine.name = readText("Enter medicine name: ");
            medicine.quantity = readInt("Enter quantity: ");
            medicine.price = readDouble("Enter price: ");
            if (medicine.quantity < 0 || medicine.price < 0) {
                cout << "Quantity and price cannot be negative.\n";
            } else if (medicines.linearSearch(medicine.id) != -1) {
                cout << "That medicine ID already exists.\n";
            } else if (medicines.findByName(medicine.name) != -1) {
                cout << "That medicine name already exists.\n";
            } else {
                medicines.addMedicine(medicine.id, medicine.name, medicine.quantity, medicine.price);
            }
        } else if (choice == 2) {
            medicines.display();
        } else if (choice == 3) {
            int id = readInt("Enter medicine ID: ");
            int amount = readInt("Enter quantity to add: ");
            if (amount <= 0) cout << "Amount must be at least 1.\n";
            else medicines.restock(id, amount);
        } else if (choice == 4) {
            medicines.searchLinear(readInt("Enter medicine ID to search: "));
        } else if (choice == 5) {
            medicines.searchBinary(readInt("Enter medicine ID to search: "));
        } else if (choice == 6) {
            medicines.bubbleSortByName();
            medicines.display();
        } else if (choice == 7 || choice == 8) {
            Order order;
            if (readOrder(order, nextOrderId, choice == 8, medicines, graph)) {
                nextOrderId++;
                if (choice == 7) customerQueue.addOrder(order);
                else priorityOrders.insert(order);
            }
        } else if (choice == 9) {
            customerQueue.display();
        } else if (choice == 10) {
            Order order;
            bool found = false;
            if (priorityOrders.removeMostUrgent(order)) {
                cout << "Processing PRIORITY order " << order.orderId << " (priority "
                     << order.priority << ") for " << order.customer << ".\n";
                found = true;
            } else if (customerQueue.removeOrder(order)) {
                cout << "Processing NORMAL order " << order.orderId << " for "
                     << order.customer << ".\n";
                found = true;
            }
            if (!found) {
                cout << "There are no orders to process.\n";
            } else if (medicines.reduceStock(order.medicineName, order.quantity)) {
                cout << "Delivery route: ";
                graph.showRoute(0, order.branch);
            } else {
                cout << "Order could not be fulfilled.\n";
            }
        } else if (choice == 11) {
            graph.showLocations();
            cout << "1. Show adjacency matrix\n2. BFS\n3. DFS\n4. Dijkstra shortest routes\n";
            int graphChoice = readInt("Choose: ");
            if (graphChoice == 1) {
                graph.displayMatrix();
            } else if (graphChoice >= 2 && graphChoice <= 4) {
                int start = readInt("Enter starting location number (0-4): ");
                if (start < 0 || start >= LOCATIONS) cout << "Invalid location number.\n";
                else if (graphChoice == 2) graph.BFS(start);
                else if (graphChoice == 3) graph.DFS(start);
                else graph.dijkstra(start);
            } else {
                cout << "Invalid graph option.\n";
            }
        } else if (choice == 12) {
            runBenchmark();
        } else if (choice == 0) {
            cout << "Thank you for using PharmaStock.\n";
        } else {
            cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
