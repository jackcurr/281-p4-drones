// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <cmath>
#include <limits>
#include <algorithm>
#include <numeric>
#include "Point.hpp"

class FASTTSPArb
{
private:
    size_t graph_size;
    std::vector<Point> graph;
    std::vector<size_t> path;

    double distance(Point &a, Point &b)
    {
        double p1 = a.x - b.x;
        double p2 = a.y - b.y;
        return (p1 * p1) + (p2 * p2);
    }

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

public:
    FASTTSPArb()
    {
        int x, y;
        std::cin >> graph_size;
        graph.reserve(graph_size);
        for (size_t i = 0; i < graph_size; ++i)
        {
            std::cin >> x >> y;
            graph.emplace_back(x, y);
        }
    }

    void calcTSP()
    {
        // PART A: Generates initial TSP approximation using Arbitrary Insertion

        // Finds the closest vertex to 0 to use for the initial tour
        size_t near_v = 1;
        double best_dist = distance(graph[0], graph[1]);
        for (size_t i = 2; i < graph_size; ++i)
        {
            double d = distance(graph[0], graph[i]);
            if (d < best_dist)
            {
                best_dist = d;
                near_v = i;
            }
        }

        path = {0, near_v};

        // Indicators of whether a vertex has already been put into path
        std::vector<bool> used(graph_size, false);
        used[0] = used[near_v] = true;

        for (size_t k = 0; k < graph_size; ++k)
        {
            if (used[k]) continue;

            double best_dist = std::numeric_limits<double>::infinity();
            size_t best_pos = SIZE_MAX;

            for (size_t i = 0; i < path.size(); ++i)
            {
                size_t a = path[i];
                size_t b = path[(i + 1) % path.size()];
                double cost = distance(graph[a], graph[k]) + distance(graph[k], graph[b]) - distance(graph[a], graph[b]);

                if (cost < best_dist)
                {
                    best_dist = cost;
                    best_pos = i + 1;
                }
            }

            path.insert(path.begin() + static_cast<long>(best_pos), k);
            used[k] = true;
        }

        // PART B: One "go-around" of 2-OPT to decrease overall path weight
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

    std::vector<Point> getGraph() { return graph; }

    std::vector<size_t> getPath() { return path; }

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