#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <map>
#include <cstring>

using namespace std;

const int MAXN = 2005;
const int MAXE = 100005;
const int INF = 1000000000;

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// отрезок из ввода
struct InputSegment {
    Point p1, p2;
    int cost;
    int id;
};

// направленное ребро
struct GeoEdge {
    int to_point_id;
    int segment_id;
    double angle;
    int id;
    int left_face = -1;
};

struct EDGE {
    int to, c;
    EDGE * inv;
    int segment_id;
};

EDGE E[MAXE];
int e_sz = 0;
vector<EDGE*> G[MAXN];
bool F[MAXN];
int S, T;

void add_e(int from, int to, int cap, int seg_id) {
    E[e_sz].to = to;
    E[e_sz].c = cap;
    E[e_sz].segment_id = seg_id;
    E[e_sz].inv = &E[e_sz + 1];
    
    E[e_sz + 1].to = from;
    E[e_sz + 1].c = 0;
    E[e_sz + 1].segment_id = seg_id;
    E[e_sz + 1].inv = &E[e_sz];
    
    G[from].push_back(&E[e_sz]);
    G[to].push_back(&E[e_sz + 1]);
    e_sz += 2;
}

int find_flow(int v, int mn = INF) {
    if (v == T) return mn;
    F[v] = true;
    for (EDGE * e : G[v]) {
        if (!F[e->to] && e->c > 0) {
            int flow = find_flow(e->to, min(mn, e->c));
            if (flow > 0) {
                e->c -= flow;
                e->inv->c += flow;
                return flow;
            }
        }
    }
    return 0;
}

bool is_point_in_polygon(Point t, const vector<InputSegment>& segments, const vector<int>& face_segments) {
    // проверяем пересечения по вертикали и горизонтали и считаем количество пересечений
    int intersect_count = 0;
    for (int seg_idx : face_segments) {
        Point p1 = segments[seg_idx].p1;
        Point p2 = segments[seg_idx].p2;
        if ((p1.y > t.y) != (p2.y > t.y)) {
            double x_intersection = (double)(p2.x - p1.x) * (t.y - p1.y) / (p2.y - p1.y) + p1.x;
            if (t.x < x_intersection) {
                intersect_count++;
            }
        }
    }
    // если точка зашла, то должна и выйти, значит если колво пересечений четное, то луч прошел мимо нашей точки
    // если колво пересечений нечетное, то луч прошел через нашу точку
    return (intersect_count % 2 == 1);
}

void dfs_cut(int v) {
    // помечает в массиве F все провинции, до которых дошла вода из потока
    F[v] = true;
    for (EDGE* e : G[v]) {
        if (!F[e->to] && e->c > 0) {
            dfs_cut(e->to);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    
    int N;
    cin >> N;
    
    vector<InputSegment> segments(N);
    map<Point, int> point_to_id;
    int point_counter = 0;
    
    for (int i = 0; i < N; ++i) {
        cin >> segments[i].p1.x >> segments[i].p1.y >> segments[i].p2.x >> segments[i].p2.y >> segments[i].cost;
        segments[i].id = i + 1;
        if (point_to_id.find(segments[i].p1) == point_to_id.end()) point_to_id[segments[i].p1] = point_counter++;
        if (point_to_id.find(segments[i].p2) == point_to_id.end()) point_to_id[segments[i].p2] = point_counter++;
    }

    Point head_quarters1, head_quarters2;
    cin >> head_quarters1.x >> head_quarters1.y >> head_quarters2.x >> head_quarters2.y;

    vector<vector<GeoEdge>> geo_graph(point_counter);
    int geo_edge_id = 0;
    
    for (int i = 0; i < N; ++i) {
        int u = point_to_id[segments[i].p1];
        int v = point_to_id[segments[i].p2];
        double angle_uv = atan2(segments[i].p2.y - segments[i].p1.y, segments[i].p2.x - segments[i].p1.x);
        double angle_vu = atan2(segments[i].p1.y - segments[i].p2.y, segments[i].p1.x - segments[i].p2.x);
        
        geo_graph[u].push_back({v, i, angle_uv, geo_edge_id++, -1});
        geo_graph[v].push_back({u, i, angle_vu, geo_edge_id++, -1});
    }
    
    for (int i = 0; i < point_counter; ++i) {
        sort(geo_graph[i].begin(), geo_graph[i].end(), [](const GeoEdge& a, const GeoEdge& b) {
            return a.angle < b.angle;
        });
    }
    
    vector<GeoEdge*> edge_by_id(geo_edge_id);
    for (int i = 0; i < point_counter; ++i) {
        for (size_t j = 0; j < geo_graph[i].size(); ++j) {
            edge_by_id[geo_graph[i][j].id] = &geo_graph[i][j];
        }
    }
    
    // выделяем провинции
    int face_counter = 0;
    vector<vector<int>> face_to_segments;
    
    for (int i = 0; i < point_counter; ++i) {
        for (size_t j = 0; j < geo_graph[i].size(); ++j) {
            if (geo_graph[i][j].left_face != -1) continue;
            
            int curr_face = face_counter++;
            vector<int> curr_face_segs;
            int curr_u = i;
            GeoEdge* curr_edge = &geo_graph[i][j];
            
            while (curr_edge->left_face == -1) {
                curr_edge->left_face = curr_face;
                curr_face_segs.push_back(curr_edge->segment_id);
                int next_u = curr_edge->to_point_id;
                int rev_edge_id = (curr_edge->id % 2 == 0) ? curr_edge->id + 1 : curr_edge->id - 1;
                
                int rev_idx_in_next = -1;
                for (size_t k = 0; k < geo_graph[next_u].size(); ++k) {
                    if (geo_graph[next_u][k].id == rev_edge_id) {
                        rev_idx_in_next = k;
                        break;
                    }
                }
                int next_edge_idx = (rev_idx_in_next - 1 + geo_graph[next_u].size()) % geo_graph[next_u].size();
                curr_u = next_u;
                curr_edge = &geo_graph[next_u][next_edge_idx];
            }
            face_to_segments.push_back(curr_face_segs);
        }
    }
    
    // ищем стартовую и конечную провинции для потока
    S = -1;
    T = -1;
    for (int f = 0; f < face_counter; ++f) {
        if (is_point_in_polygon(head_quarters1, segments, face_to_segments[f])) S = f;
        if (is_point_in_polygon(head_quarters2, segments, face_to_segments[f])) T = f;
    }
    
    for (int i = 0; i < N; ++i) {
        int f1 = edge_by_id[2 * i]->left_face;
        int f2 = edge_by_id[2 * i + 1]->left_face;
        if (f1 != -1 && f2 != -1 && f1 != f2) {
            add_e(f1, f2, segments[i].cost, segments[i].id);
        }
    }
    
    int max_flow = 0;
    while (true) {
        memset(F, 0, sizeof(F));
        int flow = find_flow(S);
        if (flow == 0) break;
        max_flow += flow;
    }

    memset(F, 0, sizeof(F));
    dfs_cut(S);
    
    vector<int> wall_segments;
    // чекаем все ребра из массива E
    for (int i = 0; i < e_sz; i += 2) {
        int u = E[i].inv->to; // откуда шло прямое ребро
        int v = E[i].to;      // куда шло прямое ребро
        
        // если один конец ребра достижим из S, а второй нет — там стена
        if (F[u] != F[v]) {
            wall_segments.push_back(E[i].segment_id);
        }
    }
    
    cout << max_flow << "\n";
    cout << wall_segments.size() << "\n";
    for (size_t i = 0; i < wall_segments.size(); ++i) {
        cout << wall_segments[i] << (i + 1 == wall_segments.size() ? "" : " ");
    }
    cout << "\n";
    
    return 0;
}