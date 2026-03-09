#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

static const int MAX_SPACES = 40;


class MonopolySpace {
public:
    string propertyName;
    string propertyColor;
    int value;
    int rent;

    MonopolySpace() {
        propertyName = "";
        propertyColor = "";
        value = 0;
        rent = 0;
    }

    MonopolySpace(string propertyName, string propertyColor, int value, int rent) {
        // just setting fields
        this->propertyName = propertyName;
        this->propertyColor = propertyColor;
        this->value = value;
        this->rent = rent;
    }

    bool isEqual(MonopolySpace other) {
        // comparing by name is enough for this project
        return propertyName == other.propertyName;
    }

    void print() {
        cout << propertyName << " | " << propertyColor
             << " | $" << value << " | Rent " << rent;
    }
};


template <typename T>
class Node {
public:
    T data;
    Node<T>* nextNode;

    Node(const T& value) {
        data = value;
        nextNode = nullptr;
    }
};


template <typename T>
class CircularLinkedList {
private:
    Node<T>* headNode;
    Node<T>* tailNode;

    // this is basically the "player token" position
    Node<T>* playerNode;

    int nodeCount;
    int passGoCount;

public:
    CircularLinkedList() {
        headNode = nullptr;
        tailNode = nullptr;
        playerNode = nullptr;
        nodeCount = 0;
        passGoCount = 0;
    }

    ~CircularLinkedList() {
        clear();
    }

    void clear() {
        if (headNode == nullptr) return;

        // break the circle so we can delete normally
        tailNode->nextNode = nullptr;

        Node<T>* cur = headNode;
        while (cur != nullptr) {
            Node<T>* nxt = cur->nextNode;
            delete cur;
            cur = nxt;
        }

        headNode = nullptr;
        tailNode = nullptr;
        playerNode = nullptr;
        nodeCount = 0;
        passGoCount = 0;
    }

    int size() const {
        return nodeCount;
    }

    int getPassGoCount() const {
        return passGoCount;
    }

    void placePlayerAtStart() {
        playerNode = headNode;
    }


    bool addSpace(const T& value) {
        if (nodeCount >= MAX_SPACES) {
            // must not corrupt the ring
            return false;
        }

        Node<T>* newNode = new Node<T>(value);

        if (headNode == nullptr) {
            // first node, it points to itself
            headNode = newNode;
            tailNode = newNode;
            newNode->nextNode = headNode;

            // putting player here is fine too
            playerNode = headNode;
        } else {
            // normal tail insert for circular list
            tailNode->nextNode = newNode;
            tailNode = newNode;
            tailNode->nextNode = headNode;
        }

        nodeCount++;
        return true;
    }


    int addMany(const vector<T>& values) {
        int added = 0;

        for (int i = 0; i < (int)values.size(); i++) {
            if (nodeCount >= MAX_SPACES) break;

            bool ok = addSpace(values[i]);
            if (ok) added++;
            else break; // should only fail if full
        }

        return added;
    }


    void move(int steps) {
        if (headNode == nullptr || playerNode == nullptr) {
            // empty board, nothing to do
            return;
        }
        if (steps <= 0) return;

        // move node-by-node (no indexing)
        for (int i = 0; i < steps; i++) {
            playerNode = playerNode->nextNode;

            // if we land back on head, we wrapped around = passed GO
            if (playerNode == headNode) {
                passGoCount++;
            }
        }
    }


    void printFromCurrent(int count) {
        if (headNode == nullptr) {
            cout << "(Board is empty)" << endl;
            return;
        }
        if (count <= 0) return;

        Node<T>* cur = (playerNode != nullptr) ? playerNode : headNode;

        // safety: never print more than the number of nodes
        int limit = count;
        if (limit > nodeCount) limit = nodeCount;

        for (int i = 0; i < limit; i++) {
            cout << "[" << i << "] ";
            cur->data.print();
            cout << endl;
            cur = cur->nextNode;
        }
    }

    void printPlayerSpace() {
        if (playerNode == nullptr) {
            cout << "(Player is not on the board yet)" << endl;
            return;
        }
        cout << "Landed on: ";
        playerNode->data.print();
        cout << endl;
    }


    bool removeByName(const string& name) {
        if (headNode == nullptr) return false;

        Node<T>* cur = headNode;
        Node<T>* prev = tailNode;

        // go around the ring once
        do {
            if (cur->data.propertyName == name) {

                // only one node case
                if (nodeCount == 1) {
                    delete cur;
                    headNode = nullptr;
                    tailNode = nullptr;
                    playerNode = nullptr;
                    nodeCount = 0;
                    passGoCount = 0;
                    return true;
                }

                // if deleting head
                if (cur == headNode) {
                    headNode = headNode->nextNode;
                    tailNode->nextNode = headNode;
                } else {
                    prev->nextNode = cur->nextNode;
                }

                // if deleting tail
                if (cur == tailNode) {
                    tailNode = prev;
                }

                // if player was on it, move them forward
                if (playerNode == cur) {
                    playerNode = cur->nextNode;
                }

                delete cur;
                nodeCount--;
                return true;
            }

            prev = cur;
            cur = cur->nextNode;
        } while (cur != headNode);

        return false;
    }


    vector<string> findByColor(const string& color) const {
        vector<string> matches;
        if (headNode == nullptr) return matches;

        Node<T>* cur = headNode;
        do {
            if (cur->data.propertyColor == color) {
                matches.push_back(cur->data.propertyName);
            }
            cur = cur->nextNode;
        } while (cur != headNode);

        return matches;
    }
};


int main() {
    srand((unsigned)time(nullptr));

    CircularLinkedList<MonopolySpace> board;

    // build board (you can add up to 40)
    vector<MonopolySpace> spaces = {
        MonopolySpace("GO", "None", 0, 0),
        MonopolySpace("Mediterranean Ave", "Brown", 60, 2),
        MonopolySpace("Community Chest", "None", 0, 0),
        MonopolySpace("Baltic Ave", "Brown", 60, 4),
        MonopolySpace("Income Tax", "None", 0, 0),
        MonopolySpace("Reading Railroad", "Railroad", 200, 25),
        MonopolySpace("Oriental Ave", "Light Blue", 100, 6),
        MonopolySpace("Chance", "None", 0, 0),
        MonopolySpace("Vermont Ave", "Light Blue", 100, 6),
        MonopolySpace("Connecticut Ave", "Light Blue", 120, 8)
    };

    int added = board.addMany(spaces);
    cout << "Added " << added << " spaces. Board size: " << board.size() << endl;

    board.placePlayerAtStart();

    // simulate turns
    for (int turn = 1; turn <= 10; turn++) {
        int roll = (rand() % 6 + 1) + (rand() % 6 + 1);

        cout << "\nTurn " << turn << endl;
        cout << "Rolled: " << roll << endl;

        board.move(roll);
        board.printPlayerSpace();
        cout << "Times passed GO: " << board.getPassGoCount() << endl;

        // show a few spaces from current spot
        board.printFromCurrent(5);
    }

    // quick test for remove/find
    cout << "\nRemoving 'Income Tax'..." << endl;
    cout << (board.removeByName("Income Tax") ? "Removed.\n" : "Not found.\n");

    cout << "Finding color 'Light Blue':" << endl;
    vector<string> blues = board.findByColor("Light Blue");
    for (int i = 0; i < (int)blues.size(); i++) {
        cout << "- " << blues[i] << endl;
    }

    return 0;
}