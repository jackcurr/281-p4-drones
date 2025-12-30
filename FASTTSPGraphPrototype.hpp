// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0

#include <iostream>
#include <limits>
#include <random>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

class FASTTSPGraph 
{
public:
    FASTTSPGraph()
    {
        GraphInput(graph);
    }
    
    void calcTSP()
    {
        outies[0]->dv = 0;
        for (size_t i = 0; i < graph_size; ++i)
        {
            auto it = std::min_element(outies.begin(), outies.end(), [](PrimPoint* &a, PrimPoint* &b){ return a->kv == b->kv? a->dv < b->dv: a->kv < b->kv; });
            auto selected = *it;
            selected->kv = true;
            if ((*it)->i != 0)
            {
                adjacencies[(*it)->pv].push_back((*it)->i);
                adjacencies[(*it)->i].push_back((*it)->pv);
                ++dist;
            }
            checkAdj(selected, graph);
        }

        // First "walk-through", records MST path
        path.push_back(0);
        for (size_t t : adjacencies[0])
        {
            traverse(t, 0);
        }

        // Second "walk-through", removes duplicates from path
        std::unordered_set<size_t> non_repeats;
        auto newEnd = std::remove_if(path.begin(), path.end(),
            [&non_repeats](size_t& val)
            {
                if (non_repeats.find(val) == non_repeats.end())
                {
                    non_repeats.insert(val);
                    return false;
                }
                return true;
            });
        path.erase(newEnd, path.end());

        // Output weight and path to std::cout
        for (size_t i = 1; i < path.size(); ++i)
        {
            weight += std::sqrt(distance(graph[path[i-1]], graph[path[i]]));
        }
        weight += std::sqrt(distance(graph[path[path.size() - 1]], graph[path[0]]));
        std::cout << weight << "\n";
        for (size_t t : path)
        {
            std::cout << t << " "; 
        }
    }
private:
    struct Point
    {
        int x, y;

        Point(int a, int b) : x(a), y(b) {};
    };

    struct PrimPoint
    {
        size_t i;
        Point v;
        bool kv = false;
        double dv = std::numeric_limits<double>::infinity();
        size_t pv;

        PrimPoint(int x, int y, size_t in) : i(in), v(x, y) {};
    };

    double distance(PrimPoint &a, PrimPoint &b)
    {
        double p1 = a.v.x - b.v.x;
        double p2 = a.v.y - b.v.y;
        return (p1 * p1) + (p2 * p2);
    }

    void traverse(size_t t, size_t p)
    {
        path.push_back(t);
        for (size_t j : adjacencies[t])
        {
            if (j != p) 
            {
                traverse(j, t);
                path.push_back(t);
            }
        }
    }

    void checkAdj(PrimPoint* &selected, std::vector<PrimPoint> &graph)
    {
        for (PrimPoint &p : graph)
        {
            if (!p.kv && distance(*selected, p) < p.dv)
            {
                p.dv = distance(*selected, p);
                p.pv = selected->i;
            }
        }
    }

    void GraphInput(std::vector<PrimPoint> &graph)
    {
        int x, y;
        std::cin >> graph_size;
        graph.reserve(graph_size);
        for (size_t i = 0; i < graph_size; ++i)
        {
            std::cin >> x >> y;
            graph.emplace_back(x, y, i);
            outies.push_back(&graph.back());
        }
    } // GraphInput()

    size_t graph_size;
    std::vector<PrimPoint> graph;
    std::vector<PrimPoint*> outies;
    std::unordered_map<size_t, std::vector<size_t>> adjacencies;
    std::vector<size_t> path;
    double weight = 0;
    size_t dist = 0;
};