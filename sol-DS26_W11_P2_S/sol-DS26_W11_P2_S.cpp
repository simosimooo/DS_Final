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
		while (parent && cur == parent->right) {
			cur = parent;
			parent = parent->parent;
		}
		return parent;
	}
	void erase(Node* node) {
		if (node->left && node->right) {
			Node* successor = getSuccessor(node);
			node->key = successor->key;
			node->value = successor->value;
			node = successor;
		}
		Node* child;
		if (node->left)child = node->left;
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
	}
public:
	BSTMap():n(0),root(nullptr){}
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
		Node* node = findNode(key);
		if (node == nullptr) { cout << "shortage\n"; return false; }
		if (node->value < value) { cout << "shortage\n"; return false; }
		if (node->value == value)erase(node);
		else node->value -= value;
		return true;
	}
	bool Export2(int key, int value) {
		Node* node = findNode(key);
		if (node == nullptr) { cout << "shortage\n"; return false; }
		if (node->value <= value)erase(node);
		else node->value -= value;
		return true;
	}
	int check(int key) {
		Node* cur = findNode(key);
		if (cur == nullptr)return 0;
		return cur->value;
	}
};

int main() {
	int Q;
	cin >> Q;
	BSTMap m1, m2, m3, m4, m5;
	while (Q--) {
		string cmd;
		cin >> cmd;
		if (cmd == "import") {
			int n, id, count;
			cin >> n >> id >> count;
			if (n == 1)m1.import(id, count);
			else if (n == 2)m2.import(id, count);
			else if (n == 3)m3.import(id, count);
			else if (n == 4)m4.import(id, count);
			else if (n == 5)m5.import(id, count);
		}
		else if (cmd == "export") {
			int n, id, count;
			cin >> n >> id >> count;
			if (n == 1)m1.Export(id, count);
			else if (n == 2)m2.Export(id, count);
			else if (n == 3)m3.Export(id, count);
			else if (n == 4)m4.Export(id, count);
			else if (n == 5)m5.Export(id, count);
		}
		else if (cmd == "transfer") {
			int n, m, id, count;
			cin >> n >> m >> id >> count;
			bool keepGo;
			int c;
			if (n == 1) {
				if (m1.check(id) < count)c = m1.check(id);
				else c = count;
				keepGo = m1.Export2(id, count);
			}
			else if (n == 2) {
				if (m2.check(id) < count)c = m2.check(id);
				else c = count;
				keepGo = m2.Export2(id, count);
			}
			else if (n == 3) {
				if (m3.check(id) < count)c = m3.check(id);
				else c = count;
				keepGo = m3.Export2(id, count);
			}
			else if (n == 4) {
				if (m4.check(id) < count)c = m4.check(id);
				else c = count;
				keepGo = m4.Export2(id, count);
			}
			else if (n == 5) {
				if (m5.check(id) < count)c = m5.check(id);
				else c = count;
				keepGo = m5.Export2(id, count);
			}
			if (!keepGo)continue;
			if (m == 1)m1.import(id, c);
			else if (m == 2)m2.import(id, c);
			else if (m == 3)m3.import(id, c);
			else if (m == 4)m4.import(id, c);
			else if (m == 5)m5.import(id, c);
		}
		else if (cmd == "check") {
			int id;
			cin >> id;
			int sum = 0;
			sum = m1.check(id) + m2.check(id) + m3.check(id) + m4.check(id) + m5.check(id);
			cout << sum << '\n';
		}
	}
}
