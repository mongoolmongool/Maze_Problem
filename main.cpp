#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> read_maze_data(int num_of_row, int num_of_col) {
    vector<vector<int>> data;
    
    vector<int> zeros(num_of_col + 1); // for indexing... index starts with 1, not 0.
    data.push_back(zeros);

    for(int i = 0; i < num_of_row; i++) {
        vector<int> row_data;
        row_data.push_back(0); // for indexing... index starts with 1, not 0;

        string s;
        cin >> s;

        for(char c : s) {
            int num = c - '0';
            row_data.push_back(num);
        }

        data.push_back(row_data);
    }

    return data;
}

void print_maze(vector<vector<int>> mz, int r, int c) {
    cout << '\n';

    for(int i = 1; i <= r; i++) {
        for(int j = 1; j <= c; j++) {
            cout << mz[i][j];
        }

        cout << '\n';
    }
}

class Vertice{
public :
    Vertice() {}
    Vertice(int a);
    ~Vertice();

    vector<Vertice*>& get_v_ptr() { return v_ptr; }

private :
    int pos;
    vector<Vertice*> v_ptr;
};

Vertice::Vertice(int a) {
    pos = a;
}

Vertice::~Vertice() {
    for(auto it = v_ptr.begin(); it != v_ptr.end(); it++) {
        (*it) = nullptr;
    }
}

class Graph{
public :
    Graph() {}
    Graph(vector<vector<int>> data); 
    ~Graph();  

    void update_v_ptr(Vertice* v1, Vertice* v2); 
    
    void print();

    // key function [TODO]
    int shortest_path();

private :
    unordered_map<int, Vertice*> all_vertices; // hashtable

    int destination;
};

//// TODO ////
int Graph::shortest_path() {
    // hashtable 두개 만들어
    // 거기다가 all_vertices의 <pos, int dist>
    // (1, 0), 나머지 (pos, -1)

    // 그리고 all_vertices의 <pos, bool visited>로 만들고
    // (pos, false)

    // 이제 dijkstra_algorithm 실행
    // av[1] = true;
    // 다음 것들 distance update(current까지의 dist + 1 < 기록된 dist인 경우)
    // 여기서 v_ptr을 이용한다.

    // return dist(destination)
}

Graph::~Graph() {
    for(auto it = all_vertices.begin(); it != all_vertices.end();) {
        delete it->second;
        it = all_vertices.erase(it);
    }
}

// all_vertices[pos - 1] 존재시 all_vertices[pos]와 connect
// all-vertices[pos - N] 존재시 all_vertices[pos]와 connect
void Graph::update_v_ptr(Vertice* v1, Vertice* v2) {
    v1->get_v_ptr().push_back(v2);
    v2->get_v_ptr().push_back(v1);
}

Graph::Graph(vector<vector<int>> data) {
    int M = data.size() - 1; // 행의 개수
    int N = data[0].size() - 1; // 열의 개수

    destination = M * N; // dijkstra용

    for(int i = 1; i <= M; i++) {
        for(int j = 1; j <= N; j++) {

            if(data[i][j] == 1) {
                int pos = N * (i - 1) + j; // !! very important!!!
                // position을 하나의 integer로 mapping 한 것임!

                Vertice* v = new Vertice(pos);

                all_vertices[pos] = v;

                if(data[i][j - 1] == 1) {
                    Vertice* a = all_vertices[pos];
                    Vertice* b = all_vertices[pos - 1];
                    
                    update_v_ptr(a, b); // connect
                }

                if(data[i - 1][j] == 1) {
                    Vertice* a = all_vertices[pos];
                    Vertice* b = all_vertices[pos - N];
                    
                    update_v_ptr(a, b); // connect
                }
            }
        }
    }
}


int main() {
    int M, N;
    cin >> M >> N;

    vector<vector<int>> maze;

    maze = read_maze_data(M, N);

    print_maze(maze, M, N);

    Graph g(maze); // maze ----> graph

    //cout << graph.shortest_path();

    return 0;
}