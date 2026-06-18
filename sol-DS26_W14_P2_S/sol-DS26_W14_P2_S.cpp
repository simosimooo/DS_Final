#include<iostream>
#include<string>
#include<list>
#include<unordered_map>
#include<queue>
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
			if ((e->src == u && e->dst == v) || (e->dst == u && e->src == v))return true;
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
	void open_station(int vid) {
		if (findVertex(vid) != nullptr) { cout << -1 << '\n'; return; }
		Vertex* newV = new Vertex(vid);
		vertices.push_back(newV);
		newV->verticesPos = --vertices.end();
	}
	void connect(int vid1, int vid2, int eid) {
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
	void close_station(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr) { cout << -1 << '\n'; return; }
		for (Edge* e : incidentEdges(v))eraseEdge(e);
		vertices.erase(v->verticesPos);
		delete v;
	}
	void remove_section(int eid) {
		Edge* e = findEdge(eid);
		if (e == nullptr) { cout << -1 << '\n'; return; }
		eraseEdge(e);
	}
	void distance(int vid1, int vid2) {
		Vertex* u = findVertex(vid1);
		Vertex* v = findVertex(vid2);
		if (u == nullptr || v == nullptr) { cout << -1 << '\n'; return; }
		if (u == v) { cout << 0 << '\n'; return; }
		unordered_map<Vertex*, int>dist;
		queue<Vertex*> que;
		dist[u] = 0;
		que.push(u);
		while (!que.empty()) {
			Vertex* cur = que.front(); que.pop();
			for (Edge* e : incidentEdges(cur)) {
				Vertex* opposite = e->src == cur ? e->dst : e->src;
				if (dist.count(opposite))continue;
				dist[opposite] = dist[cur] + 1;
				if (opposite == v) { cout << dist[opposite] << '\n'; return; }
				que.push(opposite);
			}
		}
		cout << -1 << '\n';
	}
	void farthest(int vid) {
		Vertex* v = findVertex(vid);
		if (v == nullptr) { cout << -1 << '\n'; return; }
		unordered_map<Vertex*, int> dist;
		queue<Vertex*> que;
		dist[v] = 0;
		que.push(v);
		int maxDist = -1, maxVid = -1;
		while (!que.empty()) {
			Vertex* cur = que.front(); que.pop();
			for (Edge* e : incidentEdges(cur)) {
				Vertex* opposite = e->src == cur ? e->dst : e->src;
				if (dist.count(opposite))continue;
				dist[opposite] = dist[cur] + 1;
				if (dist[opposite] > maxDist || (dist[opposite] == maxDist && maxVid > opposite->vid)) {
					maxDist = dist[opposite];
					maxVid = opposite->vid;
				}
				que.push(opposite);
			}
		}
		cout << maxVid << '\n';
	}
};
int main() {
	int Q;
	cin >> Q;
	AdjacencyGraph graph;
	while (Q--) {
		string cmd;
		cin >> cmd;
		if (cmd == "open_station") {
			int vid;
			cin >> vid;
			graph.open_station(vid);
		}
		else if (cmd == "connect") {
			int u, v, r;
			cin >> u >> v >> r;
			graph.connect(u, v, r);
		}
		else if (cmd == "close_station") {
			int s;
			cin >> s;
			graph.close_station(s);
		}
		else if (cmd == "remove_section") {
			int r;
			cin >> r;
			graph.remove_section(r);
		}
		else if (cmd == "distance") {
			int u, v;
			cin >> u >> v;
			graph.distance(u, v);
		}
		else if (cmd == "farthest") {
			int s;
			cin >> s;
			graph.farthest(s);
		}
	}
}