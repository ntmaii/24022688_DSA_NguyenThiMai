#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;  // node lá có chiều cao 1

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

int height(Node* n) { return n ? n->height : 0; }

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

// > 1: lệch trái, < -1: lệch phải
int balanceFactor(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

// ---------- Hai phép xoay cơ bản ----------
/*
        y                x
       / \              / \
      x   C    --->    A   y
     / \                  / \
    A   B                B   C
*/
Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;  // x là gốc mới
}

/*
      x                  y
     / \                / \
    A   y     --->     x   C
       / \            / \
      B   C          A   B
*/
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Cập nhật chiều cao rồi xoay nếu cần. Trả về gốc mới của cây con.
Node* rebalance(Node* n) {
    updateHeight(n);
    int bf = balanceFactor(n);

    if (bf > 1) {                                   // lệch trái
        if (balanceFactor(n->left) < 0)             // Left-Right
            n->left = rotateLeft(n->left);
        return rotateRight(n);                      // Left-Left
    }
    if (bf < -1) {                                  // lệch phải
        if (balanceFactor(n->right) > 0)            // Right-Left
            n->right = rotateRight(n->right);
        return rotateLeft(n);                       // Right-Right
    }
    return n;  // đã cân bằng
}

// ---------- Thêm / Xóa / Tìm ----------
Node* insert(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key)      n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    else return n;  // trùng khóa thì bỏ qua
    return rebalance(n);
}

Node* minNode(Node* n) {
    while (n->left) n = n->left;
    return n;
}

Node* remove(Node* n, int key) {
    if (!n) return nullptr;
    if (key < n->key) {
        n->left = remove(n->left, key);
    } else if (key > n->key) {
        n->right = remove(n->right, key);
    } else {
        // Tìm thấy node cần xóa
        if (!n->left || !n->right) {
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;  // 0 hoặc 1 con: nối con lên thay
        }
        // Có 2 con: thay bằng node nhỏ nhất bên phải
        Node* succ = minNode(n->right);
        n->key = succ->key;
        n->right = remove(n->right, succ->key);
    }
    return rebalance(n);
}

bool search(Node* n, int key) {
    while (n) {
        if (key == n->key) return true;
        n = (key < n->key) ? n->left : n->right;
    }
    return false;
}

// Duyệt giữa: luôn in ra dãy tăng dần
void inorder(Node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

// In cây nằm ngang: xoay đầu sang trái để nhìn (gốc ở bên trái)
void printTree(Node* n, int level = 0) {
    if (!n) return;
    printTree(n->right, level + 1);
    cout << string(level * 4, ' ') << n->key << "\n";
    printTree(n->left, level + 1);
}

// Giải phóng bộ nhớ
void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int main() {
    Node* root = nullptr;
    // Chèn dãy tăng dần: cây tìm kiếm thường sẽ thành "cái que", AVL thì không
    for (int x : {10, 20, 30, 40, 50, 25})
        root = insert(root, x);

    cout << "Cay AVL sau khi chen 10,20,30,40,50,25:\n";
    printTree(root);
    cout << "Duyet giua: ";
    inorder(root);
    cout << "\nChieu cao: " << height(root) << "\n";
    cout << "Tim 30: " << search(root, 30) << " | Tim 99: " << search(root, 99) << "\n";

    root = remove(root, 40);
    cout << "\nSau khi xoa 40:\n";
    printTree(root);
    cout << "Duyet giua: ";
    inorder(root);
    cout << "\n";

    destroy(root);
    return 0;
}
