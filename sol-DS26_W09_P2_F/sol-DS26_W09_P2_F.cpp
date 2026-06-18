#include<iostream>
#include<list>
using namespace std;

struct Compare {
	bool operator()(int lhs, int rhs) { return lhs > rhs; }
};

class SortedSequencePQ {
private:
	Compare comp;
	list<int> elements;
public:
	SortedSequencePQ() = default;
	void push(int v) {
		if (elements.empty()) {
			elements.push_back(v);
			return;
		}
		list<int>::iterator it = elements.begin();
		while (it != elements.end() && comp(*it, v))++it;
		if (it!=elements.end()&&*it == v) {
			elements.erase(it);
			push(2 * v);
		}
		else {
			elements.insert(it, v);
		}
	}
	void pop(int v) {
		if (elements.empty())return;
		v = -v;
		list<int>::iterator it = elements.begin();
		while (it != elements.end() && comp(*it, v))++it;
		if (it == elements.begin()) {
			elements.erase(it);
		}
		else if (it == elements.end()) {
			elements.erase(--it);
		}
		else {
			int left = *(--it) - v;
			int right = v - *(++it);
			if (left < right)elements.erase(--it);
			else elements.erase(it);
		}
	}
	void print() {
		if (elements.empty()) { cout << "empty\n"; return; }
		list<int>::iterator it = elements.begin();
		while (it != elements.end()) {
			cout << *it << ' ';
			++it;
		}
		cout << '\n';
	}
};

int main() {
	int N;
	cin >> N;
	SortedSequencePQ que;
	while (N--) {
		int v;
		cin >> v;
		if (v > 0)que.push(v);
		else if (v < 0)que.pop(v);
		else que.print();
	}
}