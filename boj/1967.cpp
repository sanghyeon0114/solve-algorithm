#include <iostream>
#include <vector>

using namespace std;

vector<int> max_node(10001, -1);
vector<int> max_distance(10001, -1);

void dfs(vector<vector<pair<int, int>>> &graph, int N, int &start_node, int current_node, int current_distance, vector<bool> visited) {
    visited[current_node] = true;
    bool is_leaf = true;
    for(auto node : graph[current_node]) {
        int n = node.first;
        int dis = node.second;
        if(!visited[n]) {
            is_leaf = false;
            dfs(graph, N, start_node, n, current_distance+dis, visited);
        }
    }
    if(!is_leaf) {
        return;
    }
    if(max_distance[start_node] < current_distance) {
        max_distance[start_node] = current_distance;
        max_node[start_node] = current_node;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 
    cout.tie(0);

    int N;
    cin >> N;

    vector<vector<pair<int, int>>> graph(N+1);

    for(int i = 0; i < N-1; i++) {
        int start, end, weight;
        cin >> start >> end >> weight;

        graph[start].push_back({end, weight});
        graph[end].push_back({start, weight});
    }

    int start_node = 1;
    
    vector<bool> visited;

    while(true) {
        visited.assign(N+1, false);
        visited[start_node] = true;

        dfs(graph, N, start_node, start_node, 0, visited);

        if(max_node[start_node] != -1 && start_node == max_node[max_node[start_node]]) {
            cout << max_distance[start_node] << "\n";
            break;
        } else {
            start_node = max_node[start_node];
        }
    }
    
    return 0;
}