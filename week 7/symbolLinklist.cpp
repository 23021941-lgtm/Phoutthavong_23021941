#include <iostream>
#include <string>

using namespace std;

template <typename Key, typename Value>
class LinkedListST {
private:
    struct Node {
        Key key;
        Value val;
        Node* next;
        Node(Key k, Value v, Node* n = nullptr) : key(k), val(v), next(n) {}
    };

    Node* head;
    int count;

public:
    LinkedListST() : head(nullptr), count(0) {}

    ~LinkedListST() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // Thêm mới hoặc cập nhật giá trị của Key
    void put(Key key, Value val) {
        for (Node* x = head; x != nullptr; x = x->next) {
            if (x->key == key) {
                x->val = val; // Cập nhật nếu đã tồn tại
                return;
            }
        }
        // Chèn vào đầu danh sách nếu chưa tồn tại
        head = new Node(key, val, head);
        count++;
    }

    // Tìm kiếm giá trị theo Key (trả về con trỏ để kiểm tra null nếu không thấy)
    Value* get(Key key) {
        for (Node* x = head; x != nullptr; x = x->next) {
            if (x->key == key) {
                return &(x->val);
            }
        }
        return nullptr;
    }

    bool contains(Key key) {
        return get(key) != nullptr;
    }

    // Xóa phần tử theo Key
    void remove(Key key) {
        Node* prev = nullptr;
        Node* curr = head;

        while (curr != nullptr && curr->key != key) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) return; // Không tìm thấy

        if (prev == nullptr) {
            head = curr->next; // Xóa nút đầu
        } else {
            prev->next = curr->next;
        }
        delete curr;
        count--;
    }

    void print() const {
        for (Node* x = head; x != nullptr; x = x->next) {
            cout << "[" << x->key << " : " << x->val << "] -> ";
        }
        cout << "NULL\n";
    }
};

int main() {
    LinkedListST<string, int> st;
    st.put("A", 10);
    st.put("B", 20);
    st.put("C", 30);
    st.put("B", 25); // Cập nhật giá trị của B

    cout << "Symbol Table (Linked List):\n";
    st.print();

    int* val = st.get("B");
    if (val) cout << "Gia tri cua B: " << *val << "\n";

    st.remove("A");
    cout << "Sau khi xoa A:\n";
    st.print();

    return 0;
}