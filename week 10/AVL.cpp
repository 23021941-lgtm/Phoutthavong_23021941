#include <iostream>
#include <algorithm> // Dùng hàm std::max

using namespace std;

// 1. Định nghĩa một nút của cây AVL
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

// Hàm lấy chiều cao của một nút (tránh lỗi truy cập con trỏ null)
int getHeight(Node* n) {
    return (n == nullptr) ? 0 : n->height;
}

// Hàm tính hệ số cân bằng (Balance Factor) = Chiều cao trái - Chiều cao phải
int getBalance(Node* n) {
    return (n == nullptr) ? 0 : getHeight(n->left) - getHeight(n->right);
}

// 2. Xoay phải (Xử lý lệch Trái - Trái)
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Thực hiện xoay
    x->right = y;
    y->left = T2;

    // Cập nhật lại chiều cao (cập nhật y trước vì y nằm dưới x)
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; // Trả về gốc mới
}

// 3. Xoay trái (Xử lý lệch Phải - Phải)
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Thực hiện xoay
    y->left = x;
    x->right = T2;

    // Cập nhật lại chiều cao
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y; // Trả về gốc mới
}

// 4. Hàm chèn một giá trị vào cây AVL
Node* insert(Node* root, int key) {
    // Bước 1: Chèn như cây nhị phân tìm kiếm (BST) bình thường
    if (root == nullptr) return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        return root; // Không chèn giá trị trùng lặp

    // Bước 2: Cập nhật chiều cao của nút hiện tại
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    // Bước 3: Kiểm tra hệ số cân bằng để xem cây có bị lệch không
    int balance = getBalance(root);

    // Trường hợp 1: Lệch Trái - Trái (Left Left)
    if (balance > 1 && key < root->left->key)
        return rotateRight(root);

    // Trường hợp 2: Lệch Phải - Phải (Right Right)
    if (balance < -1 && key > root->right->key)
        return rotateLeft(root);

    // Trường hợp 3: Lệch Trái - Phải (Left Right)
    if (balance > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // Trường hợp 4: Lệch Phải - Trái (Right Left)
    if (balance < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root; // Trả về nút gốc nếu cây đã cân bằng
}

// 5. Duyệt cây theo thứ tự Giữa (In-order) để in ra dãy số tăng dần
void inOrder(Node* root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->key << " ";
        inOrder(root->right);
    }
}

// Duyệt cây theo thứ tự Trước (Pre-order) để kiểm tra cấu trúc gốc của cây
void preOrder(Node* root) {
    if (root != nullptr) {
        cout << root->key << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

int main() {
    Node* root = nullptr;

    // Chèn các phần tử liên tiếp tăng dần (nếu là BST thường sẽ bị suy biến thành danh sách liên kết)
    int arr[] = {10, 20, 30, 40, 50, 25};
    for (int x : arr) {
        root = insert(root, x);
    }

    /* Cây AVL sau khi tự cân bằng sẽ có dạng:
            30
           /  \
         20    40
        /  \     \
       10  25     50
    */

    cout << "Duyet theo thu tu giua (tang dan): ";
    inOrder(root); // Kết quả: 10 20 25 30 40 50
    cout << "\n";

    cout << "Duyet theo thu tu truoc (goc truoc): ";
    preOrder(root); // Kết quả: 30 20 10 25 40 50
    cout << "\n";

    return 0;
}