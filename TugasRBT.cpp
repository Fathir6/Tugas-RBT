#include <iostream>
#include <string>
using namespace std;

const int LEBAR = 8;    // jarak antar node di gambar
string kanvas[40];      // isi gambar
string warna[40];       // 'R' = merah, 'B' = hitam

class Node {
private:
    int key;
    Node *right, *left, *parent;
    bool red;
public:
    Node(int key) {
        this->key = key;
        right = left = parent = NULL;
        red = true; // node baru pasti merah
    }
    void setRight(Node* right) { this->right = right; }
    void setLeft(Node* left) { this->left = left; }
    void setParent(Node* parent) { this->parent = parent; }
    void setRed(bool red) { this->red = red; }
    Node* getRight() { return right; }
    Node* getLeft() { return left; }
    Node* getParent() { return parent; }
    int getKey() { return key; }
    bool isRed() { return red; }
};

class Tree {
private:
    Node* root;
    Node* nil; // node NIL, selalu hitam
    int urutan, barisTerakhir;

    void rotateToLeft(Node* current) {
        Node* child = current->getRight();
        current->setRight(child->getLeft());
        if (child->getLeft() != nil) child->getLeft()->setParent(current);
        child->setParent(current->getParent());
        if (current->getParent() == nil) root = child;
        else if (current == current->getParent()->getLeft()) current->getParent()->setLeft(child);
        else current->getParent()->setRight(child);
        child->setLeft(current);
        current->setParent(child);
    }

    void rotateToRight(Node* current) {
        Node* child = current->getLeft();
        current->setLeft(child->getRight());
        if (child->getRight() != nil) child->getRight()->setParent(current);
        child->setParent(current->getParent());
        if (current->getParent() == nil) root = child;
        else if (current == current->getParent()->getRight()) current->getParent()->setRight(child);
        else current->getParent()->setLeft(child);
        child->setRight(current);
        current->setParent(child);
    }

    // Traversal: hasilnya langsung dicetak
    void inorder(Node* node) {
        if (node == nil) return;
        inorder(node->getLeft());
        cout << node->getKey() << " ";
        inorder(node->getRight());
    }

    void preorder(Node* node) {
        if (node == nil) return;
        cout << node->getKey() << " ";
        preorder(node->getLeft());
        preorder(node->getRight());
    }

    void postorder(Node* node) {
        if (node == nil) return;
        postorder(node->getLeft());
        postorder(node->getRight());
        cout << node->getKey() << " ";
    }

    // Gambar node ke kanvas, hasilnya kolom tengah node
    int gambar(Node* node, int depth) {
        if (node == nil) return -1;
        int kiri = gambar(node->getLeft(), depth + 1);
        int kolom = urutan * LEBAR + LEBAR / 2;
        urutan++;
        int kanan = gambar(node->getRight(), depth + 1);

        int baris = depth * 2;
        string label = "[" + to_string(node->getKey()) + (node->isRed() ? ":R]" : ":B]");
        int awal = kolom - (int)label.length() / 2;
        for (int i = 0; i < (int)label.length(); i++) {
            kanvas[baris][awal + i] = label[i];
            warna[baris][awal + i] = node->isRed() ? 'R' : 'B';
        }

        // garis ke anak kiri (/) dan anak kanan (\), ujungnya tepat di atas anak
        if (kiri != -1) {
            for (int j = kiri; j < kolom; j++) kanvas[baris + 1][j] = '-';
            kanvas[baris + 1][kiri] = '/';
            kanvas[baris + 1][kolom] = '+';
        }
        if (kanan != -1) {
            for (int j = kolom; j < kanan; j++) kanvas[baris + 1][j] = '-';
            kanvas[baris + 1][kanan] = '\\';
            kanvas[baris + 1][kolom] = '+';
        }
        if (baris > barisTerakhir) barisTerakhir = baris;
        return kolom;
    }

public:
    Tree() {
        nil = new Node(0);
        nil->setRed(false);
        root = nil;
    }

    bool add(int key) {
        // sisipkan seperti Binary Search Tree biasa
        Node* parent = nil;
        Node* current = root;
        while (current != nil) {
            parent = current;
            if (key == current->getKey()) return false; // key sudah ada
            if (key < current->getKey()) current = current->getLeft();
            else current = current->getRight();
        }
        Node* node = new Node(key);
        node->setLeft(nil);
        node->setRight(nil);
        node->setParent(parent);
        if (parent == nil) root = node;
        else if (key < parent->getKey()) parent->setLeft(node);
        else parent->setRight(node);

        // algoritma penyeimbang tree saat insert (sesuai materi)
        while (root != node && node->getParent()->isRed()) {
            if (node->getParent() == node->getParent()->getParent()->getLeft()) {
                if (node->getParent()->getParent()->getRight()->isRed()) {
                    node->getParent()->getParent()->getRight()->setRed(false);
                    node->getParent()->getParent()->setRed(true);
                    node->getParent()->setRed(false);
                    node = node->getParent()->getParent();
                } else {
                    if (node == node->getParent()->getRight()) {
                        node = node->getParent(); // baris ini tidak ada di slide, tapi wajib
                        rotateToLeft(node);
                    }
                    node->getParent()->setRed(false);
                    node->getParent()->getParent()->setRed(true);
                    rotateToRight(node->getParent()->getParent());
                }
            } else { // kebalikan dari di atas
                if (node->getParent()->getParent()->getLeft()->isRed()) {
                    node->getParent()->getParent()->getLeft()->setRed(false);
                    node->getParent()->getParent()->setRed(true);
                    node->getParent()->setRed(false);
                    node = node->getParent()->getParent();
                } else {
                    if (node == node->getParent()->getLeft()) {
                        node = node->getParent(); // baris ini tidak ada di slide, tapi wajib
                        rotateToRight(node);
                    }
                    node->getParent()->setRed(false);
                    node->getParent()->getParent()->setRed(true);
                    rotateToLeft(node->getParent()->getParent());
                }
            }
        }
        root->setRed(false);
        return true;
    }

    void show() {
        for (int i = 0; i < 40; i++) {
            kanvas[i] = string(400, ' ');
            warna[i] = string(400, ' ');
        }
        urutan = 0;
        barisTerakhir = 0;
        gambar(root, 0);

        cout << endl;
        for (int i = 0; i <= barisTerakhir; i++) {
            int akhir = (int)kanvas[i].find_last_not_of(' ');
            for (int j = 0; j <= akhir; j++) {
                if (warna[i][j] == 'R') cout << "\033[41;97m" << kanvas[i][j] << "\033[0m";
                else if (warna[i][j] == 'B') cout << "\033[100;97m" << kanvas[i][j] << "\033[0m";
                else cout << kanvas[i][j];
            }
            cout << endl;
        }
        cout << "\n\033[41;97m[R]\033[0m = merah, \033[100;97m[B]\033[0m = hitam" << endl;
        cout << "/ = ke anak kiri, \\ = ke anak kanan" << endl << endl;

        cout << "Inorder   : "; inorder(root);   cout << endl;
        cout << "Preorder  : "; preorder(root);  cout << endl;
        cout << "Postorder : "; postorder(root); cout << endl << endl;
    }
};

int main() {
    Tree tree;
    int n, angka;
    do {
        cout << "Mau insert berapa angka? (0 = keluar): ";
        cin >> n;
        for (int i = 1; i <= n; i++) {
            cout << "Angka ke-" << i << ": ";
            cin >> angka;
            if (!tree.add(angka)) cout << "Angka sudah ada, dilewati." << endl;
        }
        if (n > 0) tree.show();
    } while (n > 0);
    return 0;
}