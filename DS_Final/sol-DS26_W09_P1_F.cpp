#include<iostream>
#include<string>
#include<list>
#include<vector>
using namespace std;

struct Compare {
	bool operator()(int lhs, int rhs) { return lhs > rhs; }
};

class UnsortedSequencePQ {
private:
	Compare comp;
	list<int> elements;
	int Med() {

		list<int>elem = elements;
		vector<int> e;
		for (int i{ 0 }; i < size(); ++i) {
			list<int>::iterator it, res;
			it = res = elem.begin();
			while (it != elem.end()) {
				if (comp(*it, *res))res = it;
				++it;
			}
			e.push_back(*res);
			elem.erase(res);
		}
		int medIdx = (e.size() - 1) / 2;
		if (e.size() % 2 == 0) {
			int sum = e[medIdx] + e[medIdx + 1];
			return sum / 2;
		}
		else {
			return e[medIdx];
		}

	}
public:
	UnsortedSequencePQ() = default;
	int size() { return elements.size(); }
	bool empty() { return size() == 0; }
	void Push(int v) {
		elements.push_back(v);
	}
	void Top() {
		if (empty()) { cout << "empty\n"; return; }
		list<int>::iterator it, res;
		it = res = elements.begin();
		while (it != elements.end()) {
			if (comp(*it, *res))res = it;
			++it;
		}
		cout << *res << '\n';
	}
	void Pop() {
		if (empty()) { cout << "empty\n"; return; }
		list<int>::iterator it, res;
		it = res = elements.begin();
		while (it != elements.end()) {
			if (comp(*it, *res))res = it;
			++it;
		}
		elements.erase(res);
	}
	void Print_Bottom(int k) {
		if (empty()) { cout << "empty\n"; return; }
		if (size() < k)k = size();
		list<int> elem = elements;
		for (int i{ 0 }; i < k; ++i) {
			list<int>::iterator it, res;
			it = res = elem.begin();
			while (it != elem.end()) {
				if (comp(*res, *it))res = it;
				++it;
			}
			cout << *res << ' ';
			elem.erase(res);
		}
		cout << '\n';
	}
	void Print_Med() {
		if (empty()) { cout << "empty\n"; }
		else {
			list<int>elem = elements;
			vector<int> e;
			for (int i{ 0 }; i < size(); ++i) {
				list<int>::iterator it, res;
				it = res = elem.begin();
				while (it != elem.end()) {
					if (comp(*it, *res))res = it;
					++it;
				}
				e.push_back(*res);
				elem.erase(res);
			}
			int medIdx = (e.size() - 1) / 2;
			if (e.size() % 2 == 0) {
				int sum = e[medIdx] + e[medIdx + 1];
				cout << sum / 2 << '\n';
			}
			else {
				cout<< e[medIdx] << '\n';
			}
		}
	}
	void Sum_Under() {
		if (elements.empty()) { cout << 0 << '\n'; return; }
		int sum = 0;
		int med = Med();
		list<int>::iterator it = elements.begin();
		while (it != elements.end()) {
			if (*it < med)sum += *it;
			++it;
		}
		if (sum == 0) { cout << 0 << '\n'; return; }
		cout << sum << '\n';
	}
};

int main() {
	int N;
	cin >> N;
	UnsortedSequencePQ que;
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
		else if (cmd == "Print_Bottom") {
			int k;
			cin >> k;
			que.Print_Bottom(k);
		}
		else if (cmd == "Print_Med") {
			que.Print_Med();
		}
		else if (cmd == "Sum_Under") {
			que.Sum_Under();
		}
	}
}