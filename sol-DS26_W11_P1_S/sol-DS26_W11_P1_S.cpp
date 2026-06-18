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
			while (cur->left) {
				cur = cur->left;
			}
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
	int subtreeSize(Node* node) {
		if (node == nullptr)return 0;
		int leftS = subtreeSize(node->left);
		int rightS = subtreeSize(node->right);
		return 1 + leftS + rightS;
	}
public:
	BSTMap():n(0),root(nullptr){}
	void insert(int key, int value) {
		if (empty()) {
			root = new Node(key, value, nullptr);
			++n;
			return;
		}
		Node* cur = root;
		Node* parent = nullptr;
		while (cur != nullptr) {
			if (key == cur->key)return;
			parent = cur;
			if (key < cur->key)cur = cur->left;
			else cur = cur->right;
		}
		Node* newNode = new Node(key, value, parent);
		if (key < parent->key)parent->left = newNode;
		else parent->right = newNode;
		++n;
	}
	void find(int key) {
		Node* cur = findNode(key);
		if (cur == nullptr) { cout << -1 << '\n'; return; }
		cout << cur->value << '\n';
	}
	void subtree_size(int key) {
		Node* cur = findNode(key);
		if (cur == nullptr) { cout << -2 << '\n'; return; }
		cout << subtreeSize(cur) << '\n';
	}
	void range(int key1, int key2) {
		if (empty()) { cout << -3 << '\n'; return; }
		Node* cur = root;
		Node* res = nullptr;
		while (cur != nullptr) {
			if (key1 <= cur->key) {
				res = cur;
				cur = cur->left;
			}
			else cur = cur->right;
		}
		bool exist = false;
		while (res != nullptr && res->key <= key2) {
			cout << res->value << ' ';
			res = getSuccessor(res);
			exist = true;
		}
		if (!exist) { cout << -3 << '\n'; return; }
		cout << '\n';
	}
};
int main() {
	int T;
	cin >> T;
	while (T--) {
		BSTMap map;
		int Q;
		cin >> Q;
		while (Q--) {
			string cmd;
			cin >> cmd;
			if (cmd == "insert") {
				int k, v;
				cin >> k >> v;
				map.insert(k, v);
			}
			else if (cmd == "find") {
				int k;
				cin >> k;
				map.find(k);
			}
			else if (cmd == "subtree_size") {
				int k;
				cin >> k;
				map.subtree_size(k);
			}
			else if (cmd == "range") {
				int k1, k2;
				cin >> k1 >> k2;
				map.range(k1, k2);
			}
		}
	}
}