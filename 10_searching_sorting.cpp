#include <iostream>
using namespace std;

const int MAX = 50;

int original[MAX];
int arr[MAX];
int n;

void resetArray() {
    for (int i = 0; i < n; i++) {
        arr[i] = original[i];
    }
}

void printArray() {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

void swapValues(int a, int b) {
    int temp = arr[a];
    arr[a] = arr[b];
    arr[b] = temp;
}

void bubbleSort() {
    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swapValues(j, j + 1);
            }
        }
    }
}

void insertionSort() {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void selectionSort() {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        swapValues(i, minIndex);
    }
}

int partition(int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swapValues(i, j);
        }
    }

    swapValues(i + 1, high);
    return i + 1;
}

void quickSort(int low, int high) {

    if (low >= high) {
        return;
    }

    int p = partition(low, high);
    quickSort(low, p - 1);
    quickSort(p + 1, high);
}

int linearSearch(int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

int binarySearch(int key) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == key) {
            return mid;
        }
        else if (arr[mid] < key) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return -1;
}

int fibonacciSearch(int key) {
    int fib2 = 0;
    int fib1 = 1;
    int fibM = fib2 + fib1;

    while (fibM < n) {
        fib2 = fib1;
        fib1 = fibM;
        fibM = fib2 + fib1;
    }

    int offset = -1;

    while (fibM > 1) {

        int i = offset + fib2;
        if (i > n - 1) {
            i = n - 1;
        }

        if (arr[i] < key) {

            fibM = fib1;
            fib1 = fib2;
            fib2 = fibM - fib1;
            offset = i;
        }
        else if (arr[i] > key) {

            fibM = fib2;
            fib1 = fib1 - fib2;
            fib2 = fibM - fib1;
        }
        else {
            return i;
        }
    }

    if (fib1 == 1 && offset + 1 < n && arr[offset + 1] == key) {
        return offset + 1;
    }

    return -1;
}

int main() {
    cout << "Enter number of elements (max " << MAX << "): ";
    cin >> n;
    if (n <= 0 || n > MAX) {
        cout << "Invalid size.\n";
        return 0;
    }

    cout << "Enter " << n << " numbers: ";
    for (int i = 0; i < n; i++) {
        cin >> original[i];
    }
    resetArray();

    int choice, key, pos;

    do {
        cout << "\n1. Bubble sort\n";
        cout << "2. Insertion sort\n";
        cout << "3. Selection sort\n";
        cout << "4. Quick sort\n";
        cout << "5. Linear search\n";
        cout << "6. Binary search\n";
        cout << "7. Fibonacci search\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            resetArray();
            bubbleSort();
            cout << "Bubble sorted: ";
            printArray();
            break;

        case 2:
            resetArray();
            insertionSort();
            cout << "Insertion sorted: ";
            printArray();
            break;

        case 3:
            resetArray();
            selectionSort();
            cout << "Selection sorted: ";
            printArray();
            break;

        case 4:
            resetArray();
            quickSort(0, n - 1);
            cout << "Quick sorted: ";
            printArray();
            break;

        case 5:

            resetArray();
            cout << "Enter number to search: ";
            cin >> key;
            pos = linearSearch(key);
            if (pos == -1) cout << "Not found\n";
            else cout << key << " found at index " << pos << "\n";
            break;

        case 6:

            resetArray();
            bubbleSort();
            cout << "Sorted array: ";
            printArray();
            cout << "Enter number to search: ";
            cin >> key;
            pos = binarySearch(key);
            if (pos == -1) cout << "Not found\n";
            else cout << key << " found at index " << pos << " (in sorted array)\n";
            break;

        case 7:

            resetArray();
            bubbleSort();
            cout << "Sorted array: ";
            printArray();
            cout << "Enter number to search: ";
            cin >> key;
            pos = fibonacciSearch(key);
            if (pos == -1) cout << "Not found\n";
            else cout << key << " found at index " << pos << " (in sorted array)\n";
            break;

        case 8:
            cout << "Exiting\n";
            break;

        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 8);

    return 0;
}
