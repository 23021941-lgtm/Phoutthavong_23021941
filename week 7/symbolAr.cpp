#include <iostream>
#include <string>

using namespace std;

template <typename Key, typename Value>
class ArrayST {
private:
    Key* keys;
    Value* vals;
    int capacity;
    int count;

    // Hàm mở rộng kích thước mảng động khi đầy
    void resize(int newCap) {
        Key* tempK = new Key[newCap];
        Value* tempV = new Value[newCap];
        for (int i = 0; i < count; i++) {
            tempK[i] = keys[i];
            tempV[i] = vals[i];
        }
        delete[] keys;
        delete[] vals;
        keys = tempK;
        vals = tempV;
        capacity = newCap;
    }

public:
    ArrayST(int initCap = 10) : capacity(initCap), count(0) {
        keys = new Key[capacity];
        vals = new Value[capacity];
    }

    ~ArrayST() {
        delete[] keys;
        delete[] vals;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // Tìm kiếm nhị phân: trả về số lượng khóa nhỏ hơn key
    int rank(Key key) const {
        int lo = 0, hi = count - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (key < keys[mid]) hi = mid - 1;
            else if (key > keys[mid]) lo = mid + 1;
            else return mid;
        }
        return lo;
    }

    // Thêm mới hoặc cập nhật giá trị
    void put(Key key, Value val) {
        int i = rank(key);

        // Nếu key đã tồn tại, cập nhật giá trị
        if (i < count && keys[i] == key) {
            vals[i] = val;
            return;
        }

        // Mở rộng mảng nếu đầy
        if (count == capacity) resize(2 * capacity);

        // Dịch các phần tử lớn hơn sang phải để chèn
        for (int j = count; j > i; j--) {
            keys[j] = keys[j - 1];
            vals[j] = vals[j - 1];
        }
        keys[i] = key;
        vals[i] = val;
        count++;
    }

    // Lấy giá trị theo Key
    Value* get(Key key) {
        if (isEmpty()) return nullptr;
        int i = rank(key);
        if (i < count && keys[i] == key) {
            return &vals[i];
        }
        return nullptr;
    }

    bool contains(Key key) {
        return get(key) != nullptr;
    }

    // Xóa phần tử theo Key
    void remove(Key key) {
        if (isEmpty()) return;
        int i = rank(key);

        // Nếu không tìm thấy key
        if (i == count || keys[i] != key) return;

        // Dịch các phần tử phía sau sang trái
        for (int j = i; j < count - 1; j++) {
            keys[j] = keys[j + 1];
            vals[j] = vals[j + 1];
        }
        count--;
    }

    void print() const {
        for (int i = 0; i < count; i++) {
            cout << "[" << keys[i] << " : " << vals[i] << "] ";
        }
        cout << "\n";
    }
};

int main() {
    ArrayST<string, int> st;
    st.put("C", 30);
    st.put("A", 10);
    st.put("B", 20);
    st.put("B", 25); // Cập nhật giá trị của B

    cout << "Symbol Table (Sorted Array):\n";
    st.print(); // Sẽ in ra theo thứ tự A, B, C

    int* val = st.get("C");
    if (val) cout << "Gia tri cua C: " << *val << "\n";

    st.remove("B");
    cout << "Sau khi xoa B:\n";
    st.print();

    return 0;
}