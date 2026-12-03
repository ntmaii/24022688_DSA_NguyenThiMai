#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    vector<int> keys;        // 1 hoặc 2 khóa (tạm thời 3 khi quá tải)
    vector<Node*> children;  // rỗng nếu là lá

    bool isLeaf() const { return children.empty(); }
};

// Kết quả khi một node bị tách: (khóa giữa, node trái, node phải)
struct Split {
    bool happened = false;
    int mid = 0;
    Node* left = nullptr;
    Node* right = nullptr;
};

class Tree23 {
public:
    Node* root = nullptr;

    ~Tree23() { destroy(root); }

    // ---------- Tìm kiếm ----------
    bool search(int key) const {
        Node* n = root;
        while (n) {
            if (find(n->keys.begin(), n->keys.end(), key) != n->keys.end())
                return true;
            if (n->isLeaf()) return false;
            n = n->children[childIndex(n, key)];
        }
        return false;
    }

    // ---------- Chèn ----------
    void insert(int key) {
        if (!root) {
            root = new Node();
            root->keys.push_back(key);
            return;
        }
        Split s = insertRec(root, key);
        if (s.happened) {  // gốc bị tách -> tạo gốc mới, cây cao thêm 1
            Node* newRoot = new Node();
            newRoot->keys = {s.mid};
            newRoot->children = {s.left, s.right};
            root = newRoot;
        }
    }

    // ---------- Duyệt giữa: ra dãy tăng dần ----------
    void inorder() const {
        walk(root);
        cout << "\n";
    }

    // ---------- In từng tầng, mỗi node viết dạng [a|b] ----------
    void printLevels() const {
        vector<Node*> level;
        if (root) level.push_back(root);
        int depth = 0;
        while (!level.empty()) {
            cout << "Tang " << depth << ": ";
            vector<Node*> next;
            for (Node* n : level) {
                cout << "[";
                for (size_t i = 0; i < n->keys.size(); i++)
                    cout << (i ? "|" : "") << n->keys[i];
                cout << "]  ";
                for (Node* c : n->children) next.push_back(c);
            }
            cout << "\n";
            level = next;
            depth++;
        }
    }

private:
    // Chọn nhánh con để đi xuống
    static size_t childIndex(Node* n, int key) {
        size_t i = 0;
        while (i < n->keys.size() && key > n->keys[i]) i++;
        return i;
    }

    // Chèn vào cây con. Nếu node bị tách thì trả về Split.happened = true.
    Split insertRec(Node* n, int key) {
        if (find(n->keys.begin(), n->keys.end(), key) != n->keys.end())
            return Split();  // bỏ qua khóa trùng

        if (n->isLeaf()) {
            n->keys.push_back(key);
            sort(n->keys.begin(), n->keys.end());
        } else {
            size_t i = childIndex(n, key);
            Split s = insertRec(n->children[i], key);
            if (!s.happened) return Split();
            // Con bị tách: nhận khóa giữa vào node này, thay 1 con bằng 2 con mới
            n->keys.insert(n->keys.begin() + i, s.mid);
            n->children.erase(n->children.begin() + i);
            n->children.insert(n->children.begin() + i, s.right);
            n->children.insert(n->children.begin() + i, s.left);
        }

        // Quá tải (3 khóa) -> tách
        if (n->keys.size() == 3) {
            Node* left = new Node();
            Node* right = new Node();
            left->keys = {n->keys[0]};
            right->keys = {n->keys[2]};
            if (!n->isLeaf()) {  // lúc này node có 4 con
                left->children = {n->children[0], n->children[1]};
                right->children = {n->children[2], n->children[3]};
            }
            Split s;
            s.happened = true;
            s.mid = n->keys[1];
            s.left = left;
            s.right = right;
            delete n;  // node cũ được thay bằng left và right
            return s;
        }
        return Split();
    }

    void walk(Node* n) const {
        if (!n) return;
        for (size_t i = 0; i < n->keys.size(); i++) {
            if (!n->isLeaf()) walk(n->children[i]);
            cout << n->keys[i] << " ";
        }
        if (!n->isLeaf()) walk(n->children.back());
    }

    static void destroy(Node* n) {
        if (!n) return;
        for (Node* c : n->children) destroy(c);
        delete n;
    }
};

int main() {
    Tree23 t;
    for (int x : {10, 20, 30, 40, 50, 60, 70, 5, 15, 25}) {
        t.insert(x);
        cout << "\nSau khi chen " << x << ":\n";
        t.printLevels();
    }

    cout << "\nDuyet giua: ";
    t.inorder();
    cout << "Tim 40: " << t.search(40) << " | Tim 99: " << t.search(99) << "\n";
    return 0;
}
