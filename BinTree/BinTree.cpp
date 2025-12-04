#include <iostream>
#include <queue>
#include <stack>
#include <random>
#include <algorithm>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BinaryTree {
private:
    Node* root;

    Node* insert(Node* node, int value) {
        if (!node) return new Node(value);
        if (value < node->data) node->left = insert(node->left, value);
        else node->right = insert(node->right, value);
        return node;
    }       

    Node* findMin(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

    Node* deleteNode(Node* node, int value) {
        if (!node) return nullptr;
        if (value < node->data) node->left = deleteNode(node->left, value);
        else if (value > node->data) node->right = deleteNode(node->right, value);
        else {
            if (!node->left) return node->right;
            if (!node->right) return node->left;
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }
        return node;
    }

    void printPreOrder(Node* node) {
        if (!node) return;
        cout << node->data << " ";
        printPreOrder(node->left);
        printPreOrder(node->right);
    }

    void printInOrder(Node* node) {
        if (!node) return;
        printInOrder(node->left);
        cout << node->data << " ";
        printInOrder(node->right);
    }

    void printPostOrder(Node* node) {
        if (!node) return;
        printPostOrder(node->left);
        printPostOrder(node->right);
        cout << node->data << " ";
    }

    int maxDepth(Node* node) {
        if (!node) return 0;
        return 1 + max(maxDepth(node->left), maxDepth(node->right));
    }

    int countTwoChildren(Node* node) {
        if (!node) return 0;
        int count = (node->left && node->right) ? 1 : 0;
        return count + countTwoChildren(node->left) + countTwoChildren(node->right);
    }

    bool isMirror(Node* left, Node* right) {
        if (!left && !right) return true;
        if (!left || !right) return false;
        return (left->data == right->data) &&
            isMirror(left->left, right->right) &&
            isMirror(left->right, right->left);
    }

public:
    BinaryTree() : root(nullptr) {}

    void insert(int value) {
        root = insert(root, value);
    }

    void deleteValue(int value) {
        root = deleteNode(root, value);
    }

    void task1() {
        cout << "1. Дерево из 7 случайных чисел:\n";
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100);

        for (int i = 0; i < 7; ++i) {
            insert(dis(gen));
        }

        cout << "Прямой обход: "; printPreOrder(root); std::cout << "\n";
        cout << "Центральный обход: "; printInOrder(root); std::cout << "\n";
        cout << "Обратный обход: "; printPostOrder(root); std::cout << "\n";
    }

    void task2() {
        std::cout << "\n2. Дерево по уровням:\n";
        int values[] = { 50, 30, 70, 20, 40, 60, 80 };
        root = nullptr;
        for (int val : values) insert(val);
        printLevelOrder();

        int toDelete;
        cout << "Введите элемент для удаления: ";
        cin >> toDelete;
        deleteValue(toDelete);
        cout << "После удаления:\n";
        printLevelOrder();
    }

    void printLevelOrder() {
        if (!root) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; ++i) {
                Node* current = q.front();
                q.pop();
                cout << current->data << " ";
                if (current->left) q.push(current->left);
                if (current->right) q.push(current->right);
            }
            cout << "\n";
        }
    }

    void task3() {
        cout << "\n3. Заданное дерево:\n";
        root = new Node(50);
        root->left = new Node(30);
        root->right = new Node(60);
        root->left->left = new Node(20);
        root->left->right = new Node(40);
        root->right->left = new Node(50);
        root->right->right = new Node(70);
        printLevelOrder();
    }

    void task4() {
        cout << "\n4. Максимальная глубина: " << maxDepth(root) << "\n";
    }

    void task5() {
        cout << "5. Узлов с двумя потомками: " << countTwoChildren(root) << "\n";
    }

    void task6() {
        bool symmetric = !root ? true : isMirror(root->left, root->right);
        cout << "6. Дерево " << (symmetric ? "" : "не ") << "симметрично\n";
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    BinaryTree tree;
    tree.task1();
    tree.task2();
    tree.task3();
    tree.task4();
    tree.task5();
    tree.task6();
    return 0;
}