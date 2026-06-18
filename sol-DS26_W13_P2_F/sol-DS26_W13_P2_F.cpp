#include<iostream>
#include<string>
#include<list>
#include<vector>
#include<algorithm>
using namespace std;

class MatrixGraph {
private:
	class Vertex {
	private:
		int vid;
		int matrixIdx;
		list<Vertex*>::iterator verticesPos;
		friend class MatrixGraph;
	public:
		Vertex(int vid,int matrixIdx):vid(vid),matrixIdx(matrixIdx){}
	};
	class Edge {
	private:
		int eid;
		Vertex* src;
		Vertex* dst;
		list<Edge*>::iterator edgesPos;
		friend class MatrixGraph;
	public:
		Edge(int eid,Vertex* src,Vertex* dst):eid(eid),src(src),dst(dst){}
	};
	list<Vertex*> vertices;
	list<Edge*> edges;
	vector<vector<Edge*>> matrix;
	Vertex* findVertex(int vid) {
		for (Vertex* v : vertices)if (v->vid == vid)return v;
		return nullptr;
	}
	Edge* findEdge(int eid) {
		for (Edge* e : edges)if (e->eid == eid)return e;
		return nullptr;
	}
	list<Edge*> incidentEdges(Vertex* v) {
		if (v == nullptr)return {};
		list<Edge*> res;
		int matrixIdx = v->matrixIdx;
		for (int i{ 0 }; i < matrix.size(); ++i) {
			if (i == matrixIdx)continue;
			if (matrix[i][matrixIdx] != nullptr)res.push_back(matrix[i][matrixIdx]);
		}
		return res;
	}
	bool isAdjacent(Vertex* u, Vertex* v) {
		if (u == nullptr || v == nullptr)return false;
		return matrix[u->matrixIdx][v->matrixIdx] != nullptr || matrix[v->matrixIdx][u->matrixIdx] != nullptr;
	}
	void eraseEdge(Edge* e) {
		int srcIdx = e->src->matrixIdx;
		int dstIdx = e->dst->matrixIdx;
		matrix[srcIdx][dstIdx] = matrix[dstIdx][srcIdx] = nullptr;
		edges.erase(e->edgesPos);
		delete e;
	}
	list<int>adjacentVertices(Vertex* v) {
		list<Edge*> incidents = incidentEdges(v);
		list<int>res;
		for (Edge* e : incidents) {
			if (e->src == v)res.push_back(e->dst->vid);
			else res.push_back(e->src->vid);
		}
		return res;
	}
public:
	MatrixGraph() = default;
	void signup(int vid) {
		if (findVertex(vid) != nullptr)return;
		Vertex* newV = new Vertex(vid, vertices.size());
		vertices.push_back(newV);
		newV->verticesPos = --vertices.end();
		for (vector<Edge*>& arr : matrix) {
			arr.push_back(nullptr);
		}
		matrix.emplace_back(matrix.size() + 1, nullptr);
	}
	void make_friend(int vid1, int vid2, int eid) {
		Vertex* src = findVertex(vid1);
		Vertex* dst = findVertex(vid2);
		if (src == nullptr || dst == nullptr) { cout << "error\n"; return; }
		if (findEdge(eid) != nullptr) { cout << "error\n"; return; }
		if (isAdjacent(src, dst)) { cout << "error\n"; return; }
		Edge* newE = new Edge(eid, src, dst);
		edges.push_back(newE);
		newE->edgesPos = --edges.end();
		matrix[src->matrixIdx][dst->matrixIdx] = matrix[dst->matrixIdx][src->matrixIdx] = newE;
	}
	void leave(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr)return;
		list<Edge*> incidents = incidentEdges(v);
		for (Edge* e : incidents)eraseEdge(e);
		int matrixIdx = v->matrixIdx;
		for (int i{ 0 }; i < matrix.size(); ++i) {
			if (i == matrixIdx)continue;
			matrix[i].erase(matrix[i].begin() + matrixIdx);
		}
		matrix.erase(matrix.begin() + matrixIdx);
		for (Vertex* other : vertices) {
			if (other->matrixIdx > matrixIdx)--other->matrixIdx;
		}
		vertices.erase(v->verticesPos);
		delete v;
	}
	void break_friend(int eid) {
		Edge* e = findEdge(eid);
		if (e == nullptr)return;
		eraseEdge(e);
	}
	void popularity(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr) { cout << "error\n"; return; }
		cout << incidentEdges(v).size() << '\n';
	}
	void mutual_friends(int vid1, int vid2) {
		Vertex* u = findVertex(vid1);
		Vertex* v = findVertex(vid2);
		if (u == nullptr || v == nullptr) { cout << -1 << '\n'; return; }
		list<int>uFriends = adjacentVertices(u);
		list<int>vFriends = adjacentVertices(v);
		vector<int> mutuals;
		for (int e1 : uFriends) {
			for (int e2 : vFriends) {
				if (e1 == e2)mutuals.push_back(e1);
			}
		}
		if (mutuals.empty()) { cout << -1 << '\n'; return; }
		sort(mutuals.begin(), mutuals.end());
		for (int e : mutuals) {
			cout << e << ' ';
		}
		cout << '\n';
	}
};

int main() {
	int Q;
	cin >> Q;
	MatrixGraph graph;
	while (Q--) {
		string cmd;
		cin >> cmd;
		if (cmd == "signup") {
			int n;
			cin >> n;
			graph.signup(n);
		}
		else if (cmd == "make_friend") {
			int u, v, e;
			cin >> u >> v >> e;
			graph.make_friend(u, v, e);
		}
		else if (cmd == "leave") {
			int n;
			cin >> n;
			graph.leave(n);
		}
		else if (cmd == "break_friend") {
			int e;
			cin >> e;
			graph.break_friend(e);
		}
		else if (cmd == "popularity") {
			int n;
			cin >> n;
			graph.popularity(n);
		}
		else if (cmd == "mutual_friends") {
			int u, v;
			cin >> u >> v;
			graph.mutual_friends(u, v);
		}
	}
}