#include <iostream>
#include <vector>
#include <cmath>
#include <queue>

using Point = std::vector<double>;
using Dataset = std::vector<Point>;

double euclidean(const Point& a, const Point& b) {
    double dist = 0.0;
    for (size_t i = 0; i < a.size(); ++i)
        dist += (a[i] - b[i]) * (a[i] - b[i]);
    return std::sqrt(dist);
}

/*
    一个簇是由核心点和边界点组成的。
*/
std::vector<int> DBSCAN(const Dataset& data, double eps, int minPts) {
    int n = data.size();
    std::vector<int> labels(n, 0); // 0: unvisited, -1: noise, >=1: cluster id
    int cluster_id = 0;

    for (int i = 0; i < n; ++i) {
        if (labels[i] != 0) 
            continue; // already visited

        // Find neighbors
        std::vector<int> neighbors;
        for (int j = 0; j < n; ++j) {
            if (euclidean(data[i], data[j]) <= eps)
                neighbors.push_back(j);
        }

        if (static_cast<int>(neighbors.size()) < minPts) {
            labels[i] = -1; // 暂时标记为噪音noise；
            continue;
        }

        // New cluster
        cluster_id++;
        labels[i] = cluster_id;

        std::queue<int> seed_set;
        for (int idx : neighbors)
            seed_set.push(idx);

        /*
            从一个初始核心点出发，递归地把所有“密度可达（density-reachable）”的点都归入同一个簇。
            顺藤摸瓜；
        */
        while (!seed_set.empty()) {
            int current = seed_set.front();
            seed_set.pop();

            if (labels[current] == -1) {
                labels[current] = cluster_id; // 该噪音被修正为边界点：border point
            }

            if (labels[current] != 0) 
                continue; // already processed
            
            // 此时还不知道该点是边界点还是核心点。但无论如何，它属于当前簇。
            // 这个赋值同时也是“标记为已访问”，因为后续判断 labels[x] != 0 就会跳过它。 
            labels[current] = cluster_id;

            // Check its neighbors
            std::vector<int> current_neighbors;
            for (int j = 0; j < n; ++j) {
                if (euclidean(data[current], data[j]) <= eps)
                    current_neighbors.push_back(j);
            }

            // 如果该点是核心点，那么把它的邻居也加入队列
            if (static_cast<int>(current_neighbors.size()) >= minPts) {
                for (int idx : current_neighbors)
                    seed_set.push(idx);
            }
        }
    }

    return labels;
}

int main() {
    Dataset points = {
        {1, 2},
        {2, 2},
        {8, 7},
        {8, 8},
        {2, 3},
        {25, 80},
        {26, 82}
    };

    double eps = 1.5;
    int minPts = 2;

    std::vector<int> labels = DBSCAN(points, eps, minPts);

    for (size_t i = 0; i < labels.size(); ++i) {
        std::cout << "Point (" << points[i][0] << ", " << points[i][1] 
                  << ") -> Cluster: " << labels[i] << "\n";
    }

    return 0;
}