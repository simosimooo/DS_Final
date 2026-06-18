#include<iostream>
#include<string>
#include<list>
#include<vector>
#include<algorithm>
using namespace std;

class AdjacencyGraph {
private:
	class Edge;
	class Vertex {
	private:
		int vid;
		list<Vertex*>::iterator verticesPos;
		list<Edge*> adjacencyList;
		friend class AdjacencyGraph;
	public:
		Vertex(int vid):vid(vid){}
	};
	class Edge {
	private:
		int eid;
		Vertex* src;
		Vertex* dst;
		list<Edge*>::iterator edgesPos;
		list<Edge*>::iterator srcPos;
		list<Edge*>::iterator dstPos;
		friend class AdjacencyGraph;
	public:
		Edge(int eid,Vertex* src,Vertex* dst):eid(eid),src(src),dst(dst){}
	};
	list<Vertex*> vertices;
	list<Edge*> edges;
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
		return list<Edge*>(v->adjacencyList);
	}
	bool isAdjacent(Vertex* u, Vertex* v) {
		if (u == nullptr || v == nullptr)return false;
		list<Edge*>& check = u->adjacencyList.size() < v->adjacencyList.size() ? u->adjacencyList : v->adjacencyList;
		for (Edge* e : check) {
			if (e->src == u && e->dst == v)return true;
			if (e->dst == u && e->src == v)return true;
		}
		return false;
	}
	void eraseEdge(Edge* e) {
		e->src->adjacencyList.erase(e->srcPos);
		e->dst->adjacencyList.erase(e->dstPos);
		edges.erase(e->edgesPos);
		delete e;
	}
public:
	AdjacencyGraph() = default;
	void insert_vertex(int vid) {
		if (findVertex(vid) != nullptr) { cout << -1 << "\n"; return; }
		Vertex* newV = new Vertex(vid);
		vertices.push_back(newV);
		newV->verticesPos = --vertices.end();
	}
	void insert_edge(int vid1, int vid2, int eid) {
		Vertex* src = findVertex(vid1);
		Vertex* dst = findVertex(vid2);
		if (src == nullptr || dst == nullptr)return;
		if (findEdge(eid) != nullptr)return;
		if (isAdjacent(src, dst))return;
		Edge* newE = new Edge(eid, src, dst);
		edges.push_back(newE);
		newE->edgesPos = --edges.end();
		src->adjacencyList.push_back(newE);
		newE->srcPos = --src->adjacencyList.end();
		dst->adjacencyList.push_back(newE);
		newE->dstPos = --dst->adjacencyList.end();
	}
	void erase_vertex(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr) { cout << -1 << '\n'; return; }
		for (Edge* e : incidentEdges(v))eraseEdge(e);
		vertices.erase(v->verticesPos);
		delete v;
	}
	void erase_edge(int eid) {
		Edge* e = findEdge(eid);
		if (e == nullptr) { cout << -1 << '\n'; return; }
		eraseEdge(e);
	}
	void find_edge(int vid1,int vid2) {
		Vertex* u = findVertex(vid1);
		Vertex* v = findVertex(vid2);
		if (u == nullptr || v == nullptr) { cout << -1 << '\n'; return; }
		if (!isAdjacent(u, v)) { cout << -1 << '\n'; return; }
		list<Edge*>& check = u->adjacencyList.size() < v->adjacencyList.size() ? u->adjacencyList : v->adjacencyList;
		for (Edge* e : check) {
			if ((e->src == u && e->dst == v) || (e->dst == u && e->src == v)) {
				cout << e->eid << '\n';
				return;
			}
		}
	}
	void Vertices() {
		if (vertices.empty()) { cout << -1 << '\n'; return; }
		vector<int> res;
		for (Vertex* v : vertices) {
			res.push_back(v->vid);
		}
		sort(res.begin(), res.end());
		for (int e : res) {
			cout << e << ' ';
		}
		cout << '\n';
	}
};

int main() {
	int Q;
	cin >> Q;
	AdjacencyGraph graph;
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
		else if (cmd == "find_edge") {
			int u,v;
			cin >> u>>v;
			graph.find_edge(u,v);
		}
		else if (cmd == "vertices") {
			graph.Vertices();
		}
	}
}