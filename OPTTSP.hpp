// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include "MSTGraph.hpp"
#include "arbinsert.hpp"

class OPTTSP
{
private:

double distance(Point &a, Point &b)
{
    double p1 = a.x - b.x;
    double p2 = a.y - b.y;
    return (p1 * p1) + (p2 * p2);
}

void genPerms(size_t permLength) 
{
  if (permLength == path.size()) {
    double CLOSING_EDGE = std::sqrt(distance(graph[path[permLength - 1]], graph[path[0]]));
    // Add closing edge (last point back to 0)
    running_total += CLOSING_EDGE;
    // Check and update
    if (running_total < best_dist)
    {
        best_dist = running_total;
        best_path = path;
    }
    // Sub closing edge
    running_total -= CLOSING_EDGE;
    return;
  }  // if ..complete path

  if (!promising(path, permLength)) {
    return;
  }  // if ..not promising

  for (size_t i = permLength; i < path.size(); ++i) {
    std::swap(path[permLength], path[i]);
    double NEW_EDGE_LEN = std::sqrt(distance(graph[path[permLength - 1]], graph[path[permLength]]));
    running_total += NEW_EDGE_LEN;
    genPerms(permLength + 1);
    running_total -= NEW_EDGE_LEN;
    std::swap(path[permLength], path[i]);
  }  // for ..unpermuted elements
}  // genPerms()

bool promising(std::vector<size_t> &path, size_t permLength)
{
    // Checks to see if the unvisited vertices are low enough that it is faster to skip promising and continue
    if (path.size() - permLength < 5) return true;

    // Gets weight of all current edges in the path, if this is already over the best_dist, returns false
    double cur_dist = running_total;
    if (cur_dist > best_dist) return false;

    // Generates an MST of the unvisited vertices, finds the weight of the tree and adds it to cur_dist
    MSTGraph mst(graph, path, permLength);
    mst.calcMST();
    cur_dist += mst.getWeight();

    // Adds connecting arms from the first visited and the last visited to the closest of each respectively
    double connecting_arm = std::numeric_limits<double>::infinity();
    for (size_t i = permLength; i < path.size(); ++i)
    {
        double d = distance(graph[path[0]], graph[path[i]]);
        if (d < connecting_arm) connecting_arm = d;
    }
    cur_dist += std::sqrt(connecting_arm);
    connecting_arm = std::numeric_limits<double>::infinity();
    for (size_t i = permLength; i < path.size(); ++i)
    {
        double d = distance(graph[path[permLength - 1]], graph[path[i]]);
        if (d < connecting_arm) connecting_arm = d;
    }
    cur_dist += std::sqrt(connecting_arm);

    return cur_dist < best_dist;
}

std::vector<Point> graph;
std::vector<size_t> path;
double best_dist;
std::vector<size_t> best_path;
double running_total = 0;

public:

OPTTSP()
{
    FASTTSPArb upper_bound;
    upper_bound.calcTSP();
    graph = upper_bound.getGraph();
    path = upper_bound.getPath();
    best_path = path;
    best_dist = upper_bound.getWeight();
}

void calcTSP()
{
    genPerms(1);
}

void outputTSP()
{
    std::cout << best_dist << "\n";
    for (size_t t : best_path)
    {
        std::cout << t << " ";
    }
}
};