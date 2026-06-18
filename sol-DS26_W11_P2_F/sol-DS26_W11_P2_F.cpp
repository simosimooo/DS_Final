#include<iostream>
#include<string>
using namespace std;

class Node {
private:
	int key;
	int value;
	Node* parent;
	Node* left;
	Node* right;
	friend class BSTMap;
public:
	Node(int key,int value,Node* parent):key(key),value(value),parent(parent),left(nullptr),right(nullptr){}
};

class BSTMap {
private:
	int n;
	Node* root;

	int size() { return n; }
	bool empty() { return size() == 0; }
	Node* findNode(int key) {
		Node* cur = root;
		while (cur != nullptr) {
			if (key == cur->key)return cur;
			if (key < cur->key)cur = cur->left;
			else cur = cur->right;
		}
		return nullptr;
	}
	Node* getSuccessor(Node* node) {
		if (node->right) {
			Node* cur = node->right;
			while (cur->left)cur = cur->left;
			return cur;
		}
		Node* cur = node;
		Node* parent = node->parent;
		while (parent && parent->right == cur) {
			cur = parent;
			parent = parent->parent;
		}
		return parent;
	}
	bool erase(Node* node) {
		if (node == nullptr)return false;
		if (node->left!=nullptr && node->right!=nullptr) {
			Node* successor = getSuccessor(node);
			node->key = successor->key;
			node->value = successor->value;
			node = successor;
		}
		Node* child;
		if (node->left != nullptr)child = node->left;
		else child = node->right;
		if (node == root) {
			root = child;
			if (child != nullptr)child->parent = nullptr;
		}
		else {
			Node* parent = node->parent;
			if(child!=nullptr)child->parent = parent;
			if (node == parent->left)parent->left = child;
			else parent->right = child;
		}
		delete node;
		--n;
		return true;
	}
public:
	BSTMap() :n(0), root(nullptr) {}
	bool import(int key, int value) {
		if (empty()) {
			root = new Node(key, value, nullptr);
			++n;
			return true;
		}
		Node* cur = root;
		Node* parent = nullptr;
		while (cur != nullptr) {
			if (key == cur->key) {
				cur->value += value;
				return true;
			}
			parent = cur;
			if (key < cur->key)cur = cur->left;
			else cur = cur->right;
		}
		Node* newNode = new Node(key, value, parent);
		if (key < parent->key)parent->left = newNode;
		else parent->right = newNode;
		++n;
		return true;
	}
	bool Export(int key, int value) {
		if (empty()) { cout << "shortage\n"; return false; }
		Node* cur = findNode(key);
		if (cur == nullptr || cur->value < value) { cout << "shortage\n"; return false; }
		if (cur->value == value)return erase(cur);
		cur->value -= value;
		return true;
	}
	int check(int key) {
		Node* cur = findNode(key);
		if (cur == nullptr)return 0;
		return cur->value;
	}
};

int main() {
	int Q; cin >> Q;
	BSTMap m1, m2, m3, m4, m5;
	while (Q--) {
		string cmd;
		cin >> cmd;
		if (cmd == "import") {
			int n, k, v;
			cin >> n >> k >> v;
			if (n == 1)m1.import(k, v);
			else if (n == 2)m2.import(k, v);
			else if (n == 3)m3.import(k, v);
			else if (n == 4)m4.import(k, v);
			else if (n == 5)m5.import(k, v);
		}
		else if (cmd == "export") {
			int n, k, v;
			cin >> n >> k >> v;
			if (n == 1)m1.Export(k, v);
			else if (n == 2)m2.Export(k, v);
			else if (n == 3)m3.Export(k, v);
			else if (n == 4)m4.Export(k, v);
			else if (n == 5)m5.Export(k, v);
		}
		else if (cmd == "transfer") {
			int n, m, k, v;
			cin >> n >> m >> k >> v;
			bool keepGo = true;
			if (n == 1)keepGo=m1.Export(k, v);
			else if (n == 2)keepGo = m2.Export(k, v);
			else if (n == 3)keepGo = m3.Export(k, v);
			else if (n == 4)keepGo = m4.Export(k, v);
			else if (n == 5)keepGo = m5.Export(k, v);
			if (!keepGo)continue;
			if (m == 1)m1.import(k, v);
			else if (m == 2)m2.import(k, v);
			else if (m == 3)m3.import(k, v);
			else if (m == 4)m4.import(k, v);
			else if (m == 5)m5.import(k, v);
		}
		else if (cmd == "check") {
			int k;
			cin >> k;
			int sum = 0;
			sum = m1.check(k) + m2.check(k) + m3.check(k) + m4.check(k) + m5.check(k);
			cout << sum << '\n';
		}
	}
}