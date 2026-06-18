#include<iostream>
#include<string>
using namespace std;

enum class Status{EMPTY,OCCUPIED,DELETED};

struct Entry {
	int key;
	string value;
	Status status;

	Entry() :key(-1), status(Status::EMPTY){}
	Entry(int key,string& value):key(key),value(value),status(Status::OCCUPIED){}
	void erase() { status = Status::DELETED; }
};

class HTLinearMap {
private:
	int n;
	int N;
	Entry* bucket;
	int hashCode(int key) { return key; }
	int compress(int hash) { return hash % N; }

	Entry* findEntry(int key) {
		int hash = hashCode(key);
		int idx = compress(hash);
		int probe = 1;
		while (probe <= N && bucket[idx].status != Status::EMPTY) {
			if (bucket[idx].status == Status::OCCUPIED && bucket[idx].key == key)return &bucket[idx];
			idx = compress(idx + 1);
			++probe;
		}
		return nullptr;
	}
public:
	HTLinearMap(int N):n(0),N(N),bucket(new Entry[N]){}

	void stock(int key, string value) {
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
			if (cur.status == Status::OCCUPIED && cur.key == key)return;
			if (cur.status == Status::DELETED && !firstAvailable) {
				firstAvailable = &cur;
				break;
			}

			idx = compress(idx + 1);
			++probe;
		}
		if (!firstAvailable)return;
		*firstAvailable = Entry(key, value);
		++n;
		if (probe > N)--probe;
		cout << probe << '\n';
	}
	void release(int key) {
		Entry* cur = findEntry(key);
		if (cur == nullptr) { cout << "None\n"; return; }
		cout << cur->value << '\n';
		cur->erase();
		--n;
	}
	void check(int key) {
		Entry* cur = findEntry(key);
		if (cur == nullptr) { cout << "None\n"; return; }
		cout << cur->value << '\n';
	}
	void space() { cout << N - n << '\n'; }
	void probe(int key) {
		int hash = hashCode(key);
		int idx = compress(hash);
		int probe = 1;
		while (probe <= N && bucket[idx].status != Status::EMPTY) {
			if (bucket[idx].status == Status::OCCUPIED && bucket[idx].key == key) { cout << probe << '\n'; return; }
			idx = compress(idx + 1);
			++probe;
		}
		if (probe > N)--probe;
		cout << probe << '\n';
	}
};

int main() {
	int T;
	cin >> T;
	while (T--) {
		int Q, N;
		cin >> Q >> N;
		HTLinearMap map(N);
		while (Q--) {
			string cmd;
			cin >> cmd;
			if (cmd == "stock") {
				int k;
				string s;
				cin >> k >> s;
				map.stock(k, s);
			}
			else if (cmd == "release") {
				int k;
				cin >> k;
				map.release(k);
			}
			else if (cmd == "check") {
				int k;
				cin >> k;
				map.check(k);
			}
			else if (cmd == "space") {
				map.space();
			}
			else if (cmd == "probe") {
				int k;
				cin >> k;
				map.probe(k);
			}
		}
	}
}