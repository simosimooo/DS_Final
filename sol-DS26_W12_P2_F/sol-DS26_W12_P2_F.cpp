#include<iostream>
#include<string>
using namespace std;

enum class Status{EMPTY,OCCUPIED,DELETED};

int calKey(string& value) {
	int key = 0;
	int n = 1;
	for (int i{ 0 }; i < value.size(); ++i) {
		key += (value[i] - 'a') * n;
		n *= 26;
	}
	return key;
}

struct Entry {
	int key;
	string value;
	Status status;
	Entry():key(-1),status(Status::EMPTY){}
	Entry(string& value) :value(value), status(Status::OCCUPIED) {
		key = calKey(value);
	}
	void erase() { status = Status::DELETED; }
};

class HTLinearMap {
private:
	int n;
	int N;
	Entry* bucket;

	int hashCode(int key) { return key; }
	int compress(int hash) { return hash % N; }

	Entry* findEntry(string value) {
		int key = calKey(value);
		int hash = hashCode(key);
		int idx = compress(hash);
		int probe = 1;
		while (probe <= N && bucket[idx].status != Status::EMPTY) {
			if (bucket[idx].status == Status::OCCUPIED && bucket[idx].key == key&&bucket[idx].value==value)return &bucket[idx];
			idx = compress(idx - 1 + N);
			++probe;
		}
		return nullptr;
	}
public:
	HTLinearMap(int N):n(0),N(N),bucket(new Entry[N]){}
	void insert(string value) {
		int key = calKey(value);
		int hash = hashCode(key);
		int idx = compress(hash);
		int probe = 1;
		Entry* firstAvailable = nullptr;
		while (probe <= N) {
			Entry& cur = bucket[idx];
			if (cur.status == Status::EMPTY) {
				if (!firstAvailable)firstAvailable = &cur;
				break;
			}
			if (cur.status == Status::OCCUPIED &&cur.key==key&& cur.value == value)return;
			if (cur.status == Status::DELETED && !firstAvailable)firstAvailable = &cur;
			idx = compress(idx - 1 + N);
			++probe;
		}
		if (!firstAvailable)return;
		*firstAvailable = Entry(value);
		++n;
	}
	bool isExist(string value) {
		return findEntry(value) != nullptr;
	}
	void size() { cout << n << '\n'; }
};

int main() {
	int T;
	cin >> T;
	while (T--) {
		int Q, N;
		cin >> Q >> N;
		HTLinearMap map(N);
		string first;
		cin >> first;
		map.insert(first);
		while (--Q) {
			string p1, p2;
			cin >> p1 >> p2;
			if (map.isExist(p1) || map.isExist(p2)) {
				if (!map.isExist(p1))map.insert(p1);
				else if (!map.isExist(p2))map.insert(p2);
			}
		}
		map.size();
	}
}