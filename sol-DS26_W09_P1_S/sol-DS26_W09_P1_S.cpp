#include<iostream>
#include<string>
#include<list>
#include<vector>
using namespace std;

struct Compare {
	bool operator()(int lhs, int rhs) { return lhs > rhs; }
};

class SortedSequencePQ {
private:
	Compare comp;
	list<int>elements;
	int size() { return elements.size(); }
	bool empty() { return size() == 0; }
	int median() {
		int medIdx = (size()-1) / 2;
		list<int>::iterator it = elements.begin();
		for (int i{ 0 }; i < medIdx; ++i)++it;
		if (size() % 2 == 0) {
			int sum = *it;
			sum += *(++it);
			return sum / 2;
		}
		else return *it;
	}
public:
	SortedSequencePQ() = default;
	void Push(int v) {
		list<int>::iterator it = elements.begin();
		while (it != elements.end() && comp(*it, v))++it;
		elements.insert(it, v);
	}
	void Top() {
		if (empty()) { cout << "empty\n"; return; }
		cout << elements.front() << '\n';
	}
	void Pop() {
		if (empty()) { cout << "empty\n"; return; }
		elements.pop_front();
	}
	void Print_Top(int k) {
		if (empty()) { cout << "empty\n"; return; }
		if (size() < k)k = size();
		list<int>::iterator it = elements.begin();
		for (int i{ 0 }; i < k; ++i) {
			cout << *it << ' ';
			++it;
		}
		cout << '\n';
	}
	void Print_Med() {
		if (empty()) { cout << "empty\n"; return; }
		cout << median() << '\n';
	}
	void Sum_Over() {
		if (empty()) { cout << "0\n"; return; }
		int sum = 0;
		int med = median();
		list<int>::iterator it = elements.begin();
		while (it != elements.end()) {
			if (med < *it)sum += *it;
			++it;
		}
		cout << sum << '\n';
	}
};

int main() {
	int N;
	cin >> N;
	SortedSequencePQ que;
	while (N--) {
		string cmd;
		cin >> cmd;
		if (cmd == "Push") {
			int v;
			cin >> v;
			que.Push(v);
		}
		else if (cmd == "Top") {
			que.Top();
		}
		else if (cmd == "Pop") {
			que.Pop();
		}
		else if (cmd == "Print_Top") {
			int k;
			cin >> k;
			que.Print_Top(k);
		}
		else if (cmd == "Print_Med") {
			que.Print_Med();
		}
		else if (cmd == "Sum_Over") {
			que.Sum_Over();
		}
	}
}