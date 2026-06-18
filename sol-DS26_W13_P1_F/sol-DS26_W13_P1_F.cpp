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
	vector<vector<Edge*>>matrix;
	Vertex* findVertex(int vid) {
		for (Vertex* v : vertices)if (v->vid == vid)return v;
		return  nullptr;
	}
	Edge* findEdge(int eid) {
		for (Edge* e : edges)if (e->eid == eid)return e;
		return nullptr;
	}
	list<Edge*>incidentEdges(Vertex* v) {
		if (v == nullptr)return {};
		list<Edge*> res;
		int matrixIdx = v->matrixIdx;
		for (int i{ 0 }; i < matrix.size(); ++i) {
			if (i == matrixIdx)continue;
			if (matrix[i][matrixIdx] != nullptr)res.push_back(matrix[i][matrixIdx]);
		}
		return res;
	}
	void eraseEdge(Edge* e) {
		int srcIdx = e->src->matrixIdx;
		int dstIdx = e->dst->matrixIdx;
		matrix[srcIdx][dstIdx] = matrix[dstIdx][srcIdx] = nullptr;

		edges.erase(e->edgesPos);
		delete e;
	}
	bool isAdjacent(Vertex* u, Vertex* v) {
		if (u == nullptr || v == nullptr)return false;
		return matrix[u->matrixIdx][v->matrixIdx]!=nullptr || matrix[v->matrixIdx][u->matrixIdx]!=nullptr;
	}
public:
	MatrixGraph() = default;
	void insert_vertex(int vid) {
		if (findVertex(vid) != nullptr)return;
		Vertex* newV = new Vertex(vid, vertices.size());
		vertices.push_back(newV);
		newV->verticesPos = --vertices.end();
		for (vector<Edge*>& arr : matrix) {
			arr.push_back(nullptr);
		}
		matrix.emplace_back(matrix.size()+1,nullptr);
	}
	void insert_edge(int vid1, int vid2,int eid) {
		Vertex* src = findVertex(vid1);
		Vertex* dst = findVertex(vid2);
		if (src == nullptr || dst == nullptr)return;
		if (findEdge(eid) != nullptr)return;
		if (isAdjacent(src, dst))return;
		Edge* newE = new Edge(eid, src, dst);
		edges.push_back(newE);
		newE->edgesPos = --edges.end();
		matrix[src->matrixIdx][dst->matrixIdx] = matrix[dst->matrixIdx][src->matrixIdx] = newE;
	}
	void erase_vertex(int vid) {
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
	void erase_edge(int eid) {
		Edge* e = findEdge(eid);
		if (e == nullptr)return;
		eraseEdge(e);
	}
	void is_adjacent(int vid1, int vid2) {
		Vertex* u = findVertex(vid1);
		Vertex* v = findVertex(vid2);
		if (u == nullptr || v == nullptr) { cout << "False\n"; return; }
		cout << (isAdjacent(u, v) ? "True" : "False") << '\n';
	}
	void incident_edges(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr) { cout << -1 << '\n'; return; }
		list<Edge*> incidents = incidentEdges(v);
		vector<int> incidentV;
		for (Edge* e : incidents) {
			incidentV.push_back(e->eid);
		}
		if (incidentV.empty()) { cout << -1 << '\n'; return; }
		sort(incidentV.begin(), incidentV.end());
		for (int e : incidentV) {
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
		if (cmd == "insert_vertex") {
			int v;
			cin >> v;
			graph.insert_vertex(v);
		}
		else if (cmd == "insert_edge") {
			int u, v, e;
			cin >> u >> v >> e;
			graph.insert_edge(u, v, e);
		}
		else if (cmd == "erase_vertex") {
			int v;
			cin >> v;
			graph.erase_vertex(v);
		}
		else if (cmd == "erase_edge") {
			int e;
			cin >> e;
			graph.erase_edge(e);
		}
		else if (cmd == "is_adjacent") {
			int u, v;
			cin >> u >> v;
			graph.is_adjacent(u, v);
		}
		else if (cmd == "incident_edges") {
			int v;
			cin >> v;
			graph.incident_edges(v);
		}
	}
}