#include <iostream>
using namespace std;

const int MAX = 5;

class Deque {
    int arr[MAX];
    int front;
    int rear;
    int count;
    int mode;

public:
    Deque(int selectedMode) {
        mode = selectedMode;
        front = -1;
        rear = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX;
    }

    void pushFront(int value) {
        if (mode == 1) {
            cout << "Input-restricted deque: insert only at rear.\n";
            return;
        }
        if (isFull()) {
            cout << "Deque is full. Cannot insert at front.\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {

            front = (front - 1 + MAX) % MAX;
        }
        arr[front] = value;
        count++;
        cout << value << " inserted at front.\n";
    }

    void pushRear(int value) {
        if (isFull()) {
            cout << "Deque is full. Cannot insert at rear.\n";
            return;
        }
        if (isEmpty()) {
            front = rear = 0;
        } else {

            rear = (rear + 1) % MAX;
        }
        arr[rear] = value;
        count++;
        cout << value << " inserted at rear.\n";
    }

    void popFront() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from front.\n";
            return;
        }

        cout << arr[front] << " deleted from front.\n";
        count--;

        if (isEmpty()) {
            front = rear = -1;
        } else {
            front = (front + 1) % MAX;
        }
    }

    void popRear() {
        if (mode == 2) {
            cout << "Output-restricted deque: delete only from front.\n";
            return;
        }
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from rear.\n";
            return;
        }
        cout << arr[rear] << " deleted from rear.\n";
        count--;
        if (isEmpty()) {
            front = rear = -1;
        } else {

            rear = (rear - 1 + MAX) % MAX;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Deque elements (front -> rear): ";

        for (int i = 0, idx = front; i < count; i++) {
            cout << arr[idx] << " ";
            idx = (idx + 1) % MAX;
        }
        cout << "\n";
    }
};

int main() {
    int mode, choice = 0, value;
    cout << "===== SHOPPING MALL DEQUE =====\n";
    cout << "1. Input Restricted Deque\n";
    cout << "2. Output Restricted Deque\n";
    cout << "Select mode: ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) {
        cout << "Invalid mode.\n";
        return 0;
    }
    Deque dq(mode);

    do {
        cout << (mode == 1 ? "\n===== INPUT RESTRICTED DEQUE =====\n"
                           : "\n===== OUTPUT RESTRICTED DEQUE =====\n");
        if (mode == 2) cout << "1. Insert at Front\n";
        cout << "2. Insert at Rear\n";
        cout << "3. Delete from Front\n";
        if (mode == 1) cout << "4. Delete from Rear\n";
        cout << "5. Display\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            if (cin.eof()) return 0;
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                if (mode == 1) {
                    cout << "Input-restricted deque: insert only at rear.\n";
                    break;
                }
                cout << "Enter customer ID: ";
                if (!(cin >> value)) return 0;
                dq.pushFront(value);
                break;
            case 2:
                cout << "Enter customer ID: ";
                if (!(cin >> value)) return 0;
                dq.pushRear(value);
                break;
            case 3:
                dq.popFront();
                break;
            case 4:
                dq.popRear();
                break;
            case 5:
                dq.display();
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
