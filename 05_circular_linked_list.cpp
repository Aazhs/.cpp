#include <iostream>
#include <iomanip>
 #include <string>

using namespace std;

 class Node {
 public:
	 string type;
	 double price;
	 Node* next;

	 Node(string t, double p);
 };

 class Queue {
 public:

	 Node* tail;
	 int capacity;
	 int size;

	 explicit Queue(int maxOrders);
	 ~Queue();
	 void add();
	 void serve(bool showMessage = true);
	 void show();
	 bool isFull() const;
	 bool isEmpty() const;
 };

 Node::Node(string t, double p) {
	 type = t;
	 price = p;
	 next = nullptr;
 }

 Queue::Queue(int maxOrders) {
	 tail = nullptr;
	 capacity = maxOrders;
	 size = 0;
 }

 Queue::~Queue() {

	 while (!isEmpty()) {
		 serve(false);
	 }
 }

 bool Queue::isFull() const {
	 return size == capacity;
 }

 bool Queue::isEmpty() const {
	 return size == 0;
 }

 void Queue::add() {
	 if (isFull()) {
		 cout << "The parlor is full. Maximum orders: " << capacity << ".\n";
		 return;
	 }

	 string t;
	 double p;

	 cout << "Enter pizza type: ";
	 cin >> t;
	 cout << "Enter cost: ";
	 cin >> p;

	 if (p < 0) {
		 cout << "Cost cannot be negative. Order was not placed.\n";
		 return;
	 }

	 Node* n = new Node(t, p);

	 if (isEmpty()) {

		 tail = n;
		 tail->next = tail;
	 }
	 else {

		 n->next = tail->next;
		 tail->next = n;
		 tail = n;
	 }
	 ++size;

	 cout << "Pizza placed successfully (" << size << '/' << capacity
		  << " orders).\n";
 }

 void Queue::serve(bool showMessage) {
	 if (isEmpty()) {
		 cout << "No pizza is waiting to be served.\n";
		 return;
	 }

	 Node* n = tail->next;

	 if (n == tail) {
		 tail = nullptr;
	 }
	 else {

		 tail->next = n->next;
	 }
	 --size;

	 if (showMessage) {
		 cout << "Served pizza: " << n->type
			   << " | Cost: $" << fixed << setprecision(2) << n->price
			   << "\n";
	 }

	 delete n;
 }

 void Queue::show() {
	 if (isEmpty()) {
		 cout << "No pizzas are waiting.\n";
		 return;
	 }

	 Node* p = tail->next;
	 cout << "\nPizzas waiting to be served (" << size << '/' << capacity
		  << "):\n";

	 do {
		 cout << "Pizza type: " << p->type
			   << " | Cost: $" << fixed << setprecision(2) << p->price << "\n";
		 p = p->next;
	 } while (p != tail->next);
 }

 int main() {
	 int maxOrders;
	 cout << "Enter the maximum number of orders (M): ";
	 cin >> maxOrders;

	 if (maxOrders <= 0) {
		 cout << "M must be a positive integer.\n";
		 return 0;
	 }

	 Queue q(maxOrders);
	 int choice;

	 while (true) {
		 cout << "\n========== PIZZA MENU ==========\n";
		 cout << "1. Place pizza\n";
		 cout << "2. Serve pizza\n";
		 cout << "3. Display waiting pizzas\n";
		 cout << "4. Exit\n";
		 cout << "Enter your choice: ";

		 if (!(cin >> choice)) {
			 return 0;
		 }

		 switch (choice) {
			 case 1:
				 q.add();
				 break;
			 case 2:
				 q.serve();
				 break;
			 case 3:
				 q.show();
				 break;
			 case 4:
				 cout << "Exiting pizza menu.\n";
				 return 0;
			 default:
				 cout << "Invalid choice. Try again.\n";
		 }
	 }
 }
