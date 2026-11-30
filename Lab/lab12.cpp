#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;

class StackFullException: public runtime_error {
public:
    StackFullException(): runtime_error{"<<Error>> stack is full\n"} {}
};

class StackEmptyException: public runtime_error {
public:
    StackEmptyException(): runtime_error{"<<Error>> stack is empty\n"} {}
};

class Stack {
public:
    Stack(int cap): capacity{cap}, curSize{0} {}
    void push(int x) {
        if (curSize < capacity) {
            v.push_back(x);
            curSize++;
        } else {
            throw StackFullException{};
        }
    }
    void pop() {
        if (curSize == 0) {
            throw StackEmptyException{};
        } else {
            curSize--;
            v.pop_back();
        }
    }
    void print() const {
        cout << "Stack: ";
        for (int i{0}; i<v.size(); i++) {
            cout << v[i] << ' ';
        }
        cout << endl;
    }
private:
    vector<int> v;
    int capacity;
    int curSize;
};

int main() {
    int cap, choice;
    cout << "Enter the stack capacity: ";
    cin >> cap;

    Stack stack{cap};
    cout << "Enter a choice (1 x: push x, 2: pop, 3: print, 4: quit): ";
    cin >> choice;
    while (choice != 4) {
        try {
            if (choice == 1) {
                int x;
                cin >> x;
                stack.push(x);
            }
            else if (choice == 2) {
                stack.pop();
            }
            else {
                stack.print();
            }
        }
        catch (const runtime_error& e) {
            cout << e.what();
        }

        cout << "Enter a choice (1 x: push x, 2: pop, 3: print, 4: quit): ";
        cin >> choice;
    }

    cout << "Bye now!";

    return 0;
}
