#include<iostream>
#include<string>
#include<vector>
using namespace std;

struct Compare {
	bool operator()(int lhs, int rhs) { return lhs > rhs; }
};

class HeapPQ {
private:
	Compare comp;
	vector<int> elements;

	void swap(int idx1, int idx2) {
		int tmp = elements[idx1];
		elements[idx1] = elements[idx2];
		elements[idx2] = tmp;
	}
	void upheap(int idx) {
		if (idx == 1)return;
		int parentIdx = idx / 2;
		if (!comp(elements[parentIdx], elements[idx])) {
			swap(parentIdx, idx);
			upheap(parentIdx);
		}
	}
	void downheap(int idx) {
		int left = 2 * idx;
		int right = 2 * idx + 1;
		int child;
		if (left > size())return;
		if (left == size())child = left;
		else {
			child = comp(elements[left], elements[right]) ? left : right;
		}
		if (!comp(elements[idx], elements[child])) {
			swap(idx, child);
			downheap(child);
		}
	}
public:
	HeapPQ() { elements.push_back(-1); }
	int size() { return elements.size() - 1; }
	bool empty() { return size() == 0; }
	void push(int v) {
		elements.push_back(v);
		upheap(size());
	}
	void top() {
		if (empty()) { cout << "empty\n"; return; }
		cout << elements[1] << '\n';
	}
	void pop() {
		if (empty()) { cout << "empty\n"; return; }
		swap(1, size());
		elements.pop_back();
		downheap(1);
	}
	void print() {
		if (empty()) { cout << "empty\n"; return; }
		for (int e : elements) {
			if (e == elements[0])continue;
			cout << e << ' ';
		}
		cout << '\n';
	}
};
int main() {
	int N;
	cin >> N;
	HeapPQ que;
	while (N--) {
		string cmd;
		cin >> cmd;
		if (cmd == "push") {
			int v;
			cin >> v;
			que.push(v);
		}
		else if (cmd == "top")que.top();
		else if (cmd == "pop")que.pop();
		else if (cmd == "size")cout << que.size() << '\n';
		else if (cmd == "print")que.print();
	}
}