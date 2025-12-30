// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <cmath>
#include <limits>
#include "Point.hpp"

class FASTTSPGraph {
private:

    struct NNPoint
    {
        Point *v;
        size_t i;
        bool kv = false;

        NNPoint(Point &p, size_t in) : v(&p), i(in) {};
    };

    double distance(Point &a, Point &b)
    {
        double p1 = a.x - b.x;
        double p2 = a.y - b.y;
        return (p1 * p1) + (p2 * p2);
    }

    void GraphInput(std::vector<Point> &graph)
    {
        int x, y;
        std::cin >> graph_size;
        graph.reserve(graph_size);
        for (size_t i = 0; i < graph_size; ++i)
        {
            std::cin >> x >> y;
            graph.emplace_back(x, y);
            nn_graph.emplace_back(graph.back(), i);
        }
    } // GraphInput()

    void SwapEdges(std::vector<size_t> &path, size_t i, size_t j)
    {
        i += 1;
        while (i < j)
        {
            size_t temp = path[i];
            path[i] = path[j];
            path[j] = temp;
            ++i;
            --j;
        }
    }

    size_t graph_size;
    std::vector<Point> graph;
    std::vector<NNPoint> nn_graph;
    std::vector<size_t> path;
public:
    FASTTSPGraph()
    {
        GraphInput(graph);
        genPath();
    }

    std::vector<size_t> getPath()
    {
        return path;
    }


    void genPath()
    {
        size_t cur_v = 0;
        path.push_back(cur_v);
        nn_graph[cur_v].kv = true;
        for (size_t j = 0; j < nn_graph.size() - 1; ++j)
        {
            double best_dist = std::numeric_limits<double>::infinity();
            size_t closest_v;
            for (size_t i = 0; i < graph_size; ++i)
            {
                if (!nn_graph[i].kv && distance(*nn_graph[cur_v].v, *nn_graph[i].v) < best_dist)
                {
                    best_dist = distance(*nn_graph[cur_v].v, *nn_graph[i].v);
                    closest_v = i;
                }
            }
            path.push_back(closest_v);
            nn_graph[closest_v].kv = true;
            cur_v = closest_v;
        }
    }
    
    void calcTSP()
    {
        auto n = path.size();
        for (size_t i = 0; i < n - 1; ++i)
        {
            for (size_t j = i + 2; j < n; ++j)
            {
                double length_change = 
                    - distance(graph[path[i]], graph[path[i + 1]]) - distance(graph[path[j]], graph[path[(j + 1) % n]])
                    + distance(graph[path[i]], graph[path[j]]) + distance(graph[path[i + 1]], graph[path[(j + 1) % n]]);

                if (length_change < 0)
                {
                    SwapEdges(path, i, j);
                }
            }
        }
    }

    std::vector<Point> getGraph()
    {
        return graph;
    }

    double getWeight()
    {
        double weight = 0;
        size_t n = path.size();
        for (size_t i = 0; i < n; ++i)
        {
            weight += std::sqrt(distance(graph[path[i]], graph[path[(i+1) % n]]));
        }
        return weight;
    }

    void outputTSP()
    {
        double weight = getWeight();
        std::cout << weight << "\n";
        for (size_t t : path)
        {
            std::cout << t << " ";
        }
    }
};