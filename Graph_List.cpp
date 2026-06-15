#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#define ll long long

const ll INF = 1e18;

struct Edge {
    int dest;
    int weight;

    Edge(int d, int w = 1) : dest(d), weight(w) {}
};

class Graph {
private:
    int V; // Số lượng đỉnh
    std::vector<std::vector<Edge>> adjList;

public:
    // TODO: Triển khai constructor để khởi tạo đồ thị với V đỉnh
    Graph(int vertices) : V(vertices), adjList(vertices) {}

    // TODO: Triển khai hàm thêm cạnh có hướng từ src tới dest với trọng số weight
    void addEdge(int src, int dest, int weight = 1) {
        // Lưu ý: Nếu cạnh đã tồn tại, hãy cập nhật trọng số thay vì thêm mới
        for (Edge& temp : adjList[src]) {
            if (temp.dest == dest) {
                temp.weight = weight;
                return;
            }
        }
        adjList[src].push_back(Edge(dest, weight));
    }

    // TODO: Triển khai hàm kiểm tra xem có cạnh từ src tới dest không
    bool isEdge(int src, int dest) {
        for (const Edge& temp : adjList[src]) if (temp.dest == dest) return true;
        return false;
    }

    // TODO: Triển khai hàm lấy trọng số cạnh từ src tới dest
    int getWeight(int src, int dest) {
      for (const Edge& temp : adjList[src]) if (temp.dest == dest) return temp.weight;
      return 0;
    }

    // TODO: Triển khai hàm in danh sách kề
    void printGraph() {
        // Định dạng: i: (dest1, w1) (dest2, w2)
        // Lưu ý khoảng trắng sau dấu hai chấm và giữa các cặp cạnh
        int i = 0;
        for (std::vector<Edge> row : adjList) {
            std::cout << i++ << ":";
            for (const Edge& col : row) {
                std::cout << " (" << col.dest << ", " << col.weight << ")";
            }
            std::cout << "\n";
        }
    }

    void BFS(int startV) {
        if (V == 0) return;

        std::vector<bool> vis(V, false);
        std::queue<int> q;

        q.push(startV);
        vis[startV] = true;

        while (q.size()) {
            int u = q.front();
            q.pop();

            std::cout << u << ' ';
            
            for (const Edge& e : adjList[u]) {
                int v = e.dest;
                if (!vis[v]) {
                    q.push(v);
                    vis[v] = true;
                }
            }
        }
        std::cout << "\n";
    }

private:
    // Hàm hỗ trợ đệ quy cho DFS
    void DFS_recursive(int u, std::vector<bool>& visited) {
        visited[u] = true; // Đánh dấu đỉnh hiện tại
        std::cout << u << " "; // In ra đỉnh đang thám hiểm

        // Thử đi sâu vào từng ngã rẽ (hàng xóm)
        for (const Edge& edge : adjList[u]) {
            int v = edge.dest;
            if (!visited[v]) {
                // Đâm đầu đi tiếp vào nhánh này cho đến ngõ cụt
                DFS_recursive(v, visited); 
            }
        }
    }

public:
    void DFS(int startVertex) {
        if (V == 0) return;
        
        // Mảng đánh dấu dùng chung cho toàn bộ quá trình đệ quy
        std::vector<bool> visited(V, false);
                
        // Gọi hàm đệ quy bắt đầu từ đỉnh xuất phát
        DFS_recursive(startVertex, visited);
        
        std::cout << "\n";
    }

    void Dijkstra(const int& start, std::vector<ll>& dis, std::vector<int>& parent) {
        std::priority_queue<std::pair<ll, int>, std::vector<std::pair<ll, int>>, std::greater<std::pair<ll, int>>> pq;
        pq.push({0, start});
        dis[start] = 0;

        while (!pq.empty()) {
            std::pair<ll, int> top = pq.top();
            pq.pop();

            ll d_u = top.first;
            int u = top.second;
            if (d_u > dis[u]) continue;

            for (const Edge& e : adjList[u]) {
                int d = e.dest, w = e.weight;

                if (d_u + w < dis[d]) {
                    dis[d] = d_u + w;
                    parent[d] = u;
                    pq.push({dis[d], d});
                }
            }
        }
    }

    void BellmanFordD(const int& start, std::vector<ll>& dis, std::vector<int>& parent) {
        bool done = true;
        dis[start] = 0;


        for (int k = 0; k < V - 1; k++) {
            done = true;

            for (int i = 0; i < V; i++) {
                if (dis[i] == INF) continue;

                for (const Edge& e : adjList[i]) {
                    int d = e.dest, w = e.weight;

                    if (dis[i] + w < dis[d]) {
                        dis[d] = dis[i] + w;
                        parent[d] = i;
                        done = false;
                    }
                }
            }

            if (done) break;
        }

        if (!done) {
            for (int i = 0; i < V; i++) {
                if (dis[i] == INF) continue;
                for (const Edge& e : adjList[i]) {
                    int d = e.dest, w = e.weight;
                    if (dis[i] + w < dis[d]) {
                        dis[i] = -INF;
                    }
                }
            }
        }
    }
};

void printWay(const int& target, const std::vector<int>& parent) {
    std::stack<int> path;

    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push(cur);
    }

    while (!path.empty()) {
        std::cout << path.top() << ' ';
        path.pop();
    }
    std::cout << "\n";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;

    Graph g(n);
    std::vector<ll> dis(n, INF);
    std::vector<int> parent(n, -1);

    while (m--) { // 0 <= u, v < n
        int u, v, w;
        std::cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    g.BellmanFordD(s, dis, parent);

    int q;
    std::cin >> q;

    while (q--) {
        int target;
        std::cin >> target;

        if (dis[target] == INF) {
            std::cout << -1 << "\n";
            continue;
        } else {
            std::cout << dis[target] << "\n";
            printWay(target, parent); // The way
        }
    }
    
    return 0;
}