#include<iostream>
#include<string>
#include<vector>
using namespace std;

struct Compare {
	bool operator()(int lhs, int rhs) { return lhs < rhs; }
};

class HeapPQ {
private:
	Compare comp;
	vector<int> elements;
	int size() { return elements.size() - 1; }
	bool empty() { return size() == 0; }
	void swap(int idx1, int idx2) {
		int tmp = elements[idx1];
		elements[idx1] = elements[idx2];
		elements[idx2] = tmp;
	}
	void upheap(int idx) {
		if (idx == 1)return;
		int parent = idx / 2;
		if (!comp(elements[parent], elements[idx])) {
			swap(parent, idx);
			upheap(parent);
		}
	}
	void downheap(int idx) {
		int left = 2 * idx;
		int right = 2 * idx + 1;
		int child;
		if (left > size())return;
		if (left == size())child = left;
		else child = comp(elements[left], elements[right]) ? left : right;
		if (!comp(elements[idx], elements[child])) {
			swap(idx, child);
			downheap(child);
		}
	}
public:
	HeapPQ() { elements.push_back(-1); }
	void submit(int p) {
		elements.push_back(p);
		upheap(size());
	}
	void execute() {
		if (empty()) { cout << "idle\n"; return; }
		cout << elements[1] << '\n';
		swap(1, size());
		elements.pop_back();
		downheap(1);
	}
	void peek() {
		if (empty()) { cout << "idle\n"; return; }
		cout << elements[1] << '\n';
	}
	void count() {
		cout << size() << '\n';
	}
	void cancel(int p) {
		int idx = 0;
		for (int i{ 1 }; i<=size(); ++i) {
			if (elements[i] == p) {
				idx = i;
				break;
			}
		}
		if (idx == 0) { cout << "not_found\n"; return; }
		int q = elements[size()];
		swap(idx, size());
		elements.pop_back();
		if(comp(p,q))downheap(idx);
		else upheap(idx);
	}
	void update(int p, int q) {
		int idx = 0;
		for (int i{ 1 }; i <= size(); ++i) {
			if (elements[i] == p) {
				idx = i;
				break;
			}
		}
		elements[idx] = q;
		if (comp(p, q))downheap(idx);
		else upheap(idx);
	}
};
int main() {
	int N;
	cin >> N;
	HeapPQ que;
	while (N--) {
		string cmd;
		cin >> cmd;
		if (cmd == "submit") {
			int p;
			cin >> p;
			que.submit(p);
		}
		else if (cmd == "execute") {
			que.execute();
		}
		else if (cmd == "peek") {
			que.peek();
		}
		else if (cmd == "count") {
			que.count();
		}
		else if (cmd == "cancel") {
			int p;
			cin >> p;
			que.cancel(p);
		}
		else if (cmd == "update") {
			int p, q;
			cin >> p >> q;
			que.update(p, q);
		}
	}
}