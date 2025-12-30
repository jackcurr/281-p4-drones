// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <cmath>
#include <limits>
#include <algorithm>
#include <numeric>
#include "Point.hpp"

using std::cin;

enum class VertexType {
    main, border, med
};

class MSTGraph
{
public:
    MSTGraph()
    {
        GraphInput(graph);
    }
    
    // Only used for MST generation in OPTTSP
    MSTGraph(std::vector<Point> &graph_in, std::vector<size_t> &path, size_t permLength)
    {
        graph_size = path.size() - permLength;
        graph.vertices.reserve(graph_size);
        for (size_t i = permLength; i < path.size(); ++i)
        {
            // Each vertex is set with VertexType::main so that each vertex can be compared with one another, as location is not relevent to the OPTTSP MST
            graph.vertices.emplace_back(graph_in[path[i]].x, graph_in[path[i]].y, i - permLength, VertexType::main);
            outies.push_back(&graph.vertices.back());
        }
    }

    void calcMST()
    {
        outies[0]->dv = 0;
        for (size_t i = 0; i < graph_size; ++i)
        {
            auto it = std::min_element(outies.begin(), outies.end(), [](PrimPoint* &a, PrimPoint* &b)
            { 
                if (a->kv && !b->kv) return false;
                if (!a->kv && b->kv) return true;
                if (a->kv && b->kv) return false;
                return a->dv < b->dv;
            });
            auto selected = *it;
            selected->kv = true;
            checkAdj(selected, graph);
        }
    }

    void outputMST()
    {
        double weight = getWeight();
        std::cout << weight << "\n";

        for (PrimPoint &p : graph.vertices)
        {
            if (p.i != 0) std::cout << std::min(p.i, p.pv) << " " << std::max(p.i, p.pv) << "\n";
        }
    }

    double getWeight()
    {
        double weight = 0;
        for (PrimPoint &p : graph.vertices) weight += std::sqrt(p.dv);
        return weight;
    }
    
private:

    struct PrimPoint
    {
        // TODO: Check to see if possible to use different vector with indices instead?
        size_t i;
        Point v;
        bool kv = false;
        double dv = std::numeric_limits<double>::infinity();
        size_t pv;
        VertexType type;

        PrimPoint(int a, int b, size_t id, VertexType t) : i(id), v(a, b), pv(0), type(t) {};
    };

    struct CampusPrim
    {
        std::vector<PrimPoint> vertices;
    };

    double distance(PrimPoint* &a, PrimPoint &b)
    {
        double p1 = a->v.x - b.v.x;
        double p2 = a->v.y - b.v.y;
        return (p1 * p1) + (p2 * p2);
    }

    void checkAdj(PrimPoint* &selected, CampusPrim &graph)
    {
        for (PrimPoint &p : graph.vertices)
        {
            if ((p.type == selected->type || selected->type == VertexType::border || p.type == VertexType::border) // Checks if there is a valid edge between points (either one is on a border or both are the same type)
                && !p.kv && distance(selected, p) < p.dv)
            {
                p.dv = distance(selected, p);
                p.pv = selected->i;
            }
        }
    }


    void GraphInput(CampusPrim &graph)
    {
        int x, y;
        cin >> graph_size;
        graph.vertices.reserve(graph_size);
        for (size_t i = 0; i < graph_size; ++i)
        {
            cin >> x >> y;
            VertexType type = (x < 0 && y < 0) ? VertexType::med : ((x == 0 && y <= 0) || (x <= 0 && y == 0)) ? VertexType::border : VertexType::main;
            graph.vertices.emplace_back(x, y, i, type);
            outies.push_back(&graph.vertices.back());
        }
    } // GraphInput()

    CampusPrim graph;
    std::vector<PrimPoint*> outies;
    size_t graph_size;
};