#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int key;
    int frequency;
    Node* next;

    Node(int k) {
        key = k;
        frequency = 1;
        next = nullptr;
    }
};

class Hashmap {
    private:
        vector<Node*> buckets;
        int capacity;

        int hashFunction(int key) {
            return ((key % capacity) + capacity) % capacity;
        }
    
    public:
        Hashmap(int size) {
            capacity = size;
            buckets.resize(capacity, nullptr);
        }

        void insert(int key) {
            int index = hashFunction(key);
            Node* current = buckets[index];

            while(current != nullptr) {
                if(current -> key == key) {
                    current -> frequency++;
                    return;
                }

                current = current -> next;
            }

            Node* newNode = new Node(key);

            newNode -> next = buckets[index];
            buckets[index] = newNode;
        }

        bool get(int key, int& frequency) {
            int index = hashFunction(key);
            Node* current = buckets[index];

            while(current != nullptr) {
                if(current -> key == key) {
                    frequency = current -> frequency;
                    return true;
                }

                current = current -> next;
            }

            return false;
        }

        void display() {
            for(int i=0; i<capacity; i++) {
                cout<<"Bucket "<<i<<": ";
                Node* current = buckets[i];

                while(current != nullptr) {
                    cout<<"("<<current -> key<<", "<<current -> frequency<<") -> ";

                    current = current -> next;
                }

                cout<<"NULL"<<endl;
            }
        }

        ~Hashmap() {
            for(int i=0; i<capacity; i++) {
                Node* current = buckets[i];

                while(current != nullptr) {
                    Node* temp = current;
                    current = current -> next;

                    delete temp;
                }
            }
        }
};

int main() {
    int arr[] = {5, 3, 7, 3, 8, 5, 5, 2};

    int n = sizeof(arr) / sizeof(arr[0]);

    Hashmap hashmap(5);

    for(int i=0; i<n; i++) {
        hashmap.insert(arr[i]);
    }

    hashmap.display();

    int frequency;

    if(hashmap.get(5, frequency)) {
        cout<<"Frequency of 5: "<<frequency<<endl;
    } else {
        cout<<"Key not found"<<endl;
    }

    return 0;
}
