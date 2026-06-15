#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using ll = long long;
const ll INF = 1e18;

struct Edge {
    int dest, weight;

    Edge(const int& d, const int& w) : dest(d), weight(w) {}
};

class Graph {
private:
    int V; // Số lượng đỉnh
    std::vector<std::vector<Edge>> adjList;

public:
    Graph(const int& vertices) : V(vertices), adjList(vertices) {}

    void addEdge(const int& src, const int& dest, const int& weight) {
        adjList[src].push_back(Edge(dest, weight));
    }

    void Dijkstra(const ll& s, std::vector<ll>& dis, std::vector<int>& parent) {
        std::priority_queue<std::pair<ll, ll>, std::vector<std::pair<ll, ll>>, std::greater<std::pair<ll, ll>>> pq;
        std::vector<bool> vis(V, false);
 
        pq.push({0, s});
        dis[s] = 0;
 
        while (!pq.empty()) {
            std::pair<ll, ll> top = pq.top();
            pq.pop();
            ll d_u = top.first, diem = top.second;
 
            if (d_u > dis[diem]) continue;
 
            for (const Edge& e : adjList[diem]) {
                ll d = e.dest, w = e.weight;
                if (d_u + w < dis[d]) {
                    dis[d] = d_u + w;
                    parent[d] = diem;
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
                        dis[d] = -INF;
                    }
                }
            }
        }
    }

// ===================================================
    void FloydWarshall(std::vector<std::vector<ll>>& dis) {
        // Bước 1: Khởi tạo ma trận khoảng cách ban đầu
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j) dis[i][j] = 0;
                else dis[i][j] = INF;
            }
        }

        // Đổ các cạnh hiện có trong adjList vào ma trận dis
        for (int i = 0; i < V; i++) {
            for (const Edge& e : adjList[i]) {
                // Nếu đồ thị có đa cạnh, ta chỉ giữ lại cạnh có trọng số nhỏ nhất
                dis[i][e.dest] = std::min(dis[i][e.dest], (ll)e.weight);
            }
        }

        // Bước 2: 3 vòng lặp thần thánh của Floyd - Warshall
        // CHÚ Ý CỰC KỲ QUAN TRỌNG: Vòng lặp đỉnh trung gian K ĐẢM BẢO phải nằm NGOÀI cùng!
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    // Kiểm tra xem có đường đi hợp lệ từ i đến k và từ k đến j không
                    if (dis[i][k] != INF && dis[k][j] != INF) {
                        if (dis[i][k] + dis[k][j] < dis[i][j]) {
                            dis[i][j] = dis[i][k] + dis[k][j];
                        }
                    }
                }
            }
        }

        // Bước 3: Kiểm tra chu trình âm (Tùy chọn nâng cao)
        // Nếu một đỉnh có đường đi tự thân dis[i][i] < 0, đồ thị dính chu trình âm
        for (int i = 0; i < V; i++) {
            if (dis[i][i] < 0) {
                // Đồ thị chứa chu trình âm
                // Tùy theo đề bài yêu cầu xử lý thế nào, bạn có thể gán đánh dấu ở đây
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

    while (m--) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }


    
    
    return 0;
}