#include "graph.h"
#include <limits.h>

Node nodes[NODE_COUNT] = {
    {"Starting Point", 'A', {110, 160}},
    {"Residential",    'B', {320, 120}},
    {"Hospital",       'C', {180, 330}},
    {"Market",         'D', {410, 300}},
    {"School",         'E', {120, 530}},
    {"Police Station", 'F', {410, 510}},
    {"Shelter",        'G', {640, 420}},
    {"Safe Zone",      'H', {690, 160}}
};

/*  Balanced road costs for 50 starting Life Points:
 *   Optimal  A->C->E->F->H    :  7+ 9+ 5+12 = 33  (17 LP margin)
 *   Alt 1    A->C->D->H       :  7+11+17    = 35  (15 LP margin)
 *   Alt 2    A->B->H          : 13+22       = 35  (15 LP margin)
 *   Alt 3    A->C->D->F->H    :  7+11+ 6+12 = 36  (14 LP margin)
 *   Alt 4    A->C->E->F->G->H :  7+ 9+ 5+ 8+ 7 = 36 (14 LP margin)
 *   Detour   A->B->D->F->H    : 13+ 9+ 6+12 = 40  (10 LP margin)
 *   Long     A->B->D->F->G->H : 13+ 9+ 6+ 8+ 7 = 43 ( 7 LP margin)
 */
Edge edges[EDGE_COUNT] = {
/*  from  to  wt  origWt  blk   bridge flood  floodEnd */
    {0,   1,  13, 13, false, false, false, 0.0}, /* A-B  Residential bypass    */
    {0,   2,   7,  7, false, false, false, 0.0}, /* A-C  Hospital road         */
    {1,   3,   9,  9, false, false, false, 0.0}, /* B-D  Market road           */
    {2,   3,  11, 11, false, false, false, 0.0}, /* C-D  Cross-city road       */
    {2,   4,   9,  9, false, false, false, 0.0}, /* C-E  School road           */
    {3,   5,   6,  6, false, true,  false, 0.0}, /* D-F  Police viaduct        */
    {3,   7,  17, 17, false, true,  false, 0.0}, /* D-H  Eastern highway bridge*/
    {4,   5,   5,  5, false, false, false, 0.0}, /* E-F  School-Station road   */
    {5,   6,   8,  8, false, true,  false, 0.0}, /* F-G  Shelter river bridge  */
    {6,   7,   7,  7, false, false, false, 0.0}, /* G-H  Shelter bypass        */
    {1,   7,  22, 22, false, true,  false, 0.0}, /* B-H  Long northern bridge  */
    {5,   7,  12, 12, false, true,  false, 0.0}  /* F-H  Suspension bridge     */
};

int graph[NODE_COUNT][NODE_COUNT];

void InitializeGraph(void)
{
    for (int i = 0; i < NODE_COUNT; i++)
    {
        for (int j = 0; j < NODE_COUNT; j++)
        {
            graph[i][j] = (i == j) ? 0 : INT_MAX;
        }
    }

    for (int i = 0; i < EDGE_COUNT; i++)
    {
        int u = edges[i].from;
        int v = edges[i].to;

        edges[i].weight = edges[i].originalWeight;
        edges[i].blocked = false;
        edges[i].flooded = false;
        edges[i].floodEndTime = 0.0;

        graph[u][v] = edges[i].weight;
        graph[v][u] = edges[i].weight;
    }
}

int GetEdgeIndex(int u, int v)
{
    for (int i = 0; i < EDGE_COUNT; i++)
    {
        if ((edges[i].from == u && edges[i].to == v) ||
            (edges[i].from == v && edges[i].to == u))
        {
            return i;
        }
    }
    return -1;
}

void BlockEdge(int edgeIndex)
{
    if (edgeIndex < 0 || edgeIndex >= EDGE_COUNT)
        return;

    int u = edges[edgeIndex].from;
    int v = edges[edgeIndex].to;

    edges[edgeIndex].blocked = true;
    edges[edgeIndex].flooded = false;
    edges[edgeIndex].floodEndTime = 0.0;

    graph[u][v] = INT_MAX;
    graph[v][u] = INT_MAX;
}

void RestoreEdge(int edgeIndex)
{
    if (edgeIndex < 0 || edgeIndex >= EDGE_COUNT)
        return;

    int u = edges[edgeIndex].from;
    int v = edges[edgeIndex].to;

    edges[edgeIndex].blocked = false;
    edges[edgeIndex].flooded = false;
    edges[edgeIndex].floodEndTime = 0.0;
    edges[edgeIndex].weight = edges[edgeIndex].originalWeight;

    graph[u][v] = edges[edgeIndex].weight;
    graph[v][u] = edges[edgeIndex].weight;
}

void ApplyEdgeFloodBoost(int edgeIndex, int extraCost, double durationSeconds)
{
    if (edgeIndex < 0 || edgeIndex >= EDGE_COUNT)
        return;
    if (edges[edgeIndex].blocked)
        return;

    int u = edges[edgeIndex].from;
    int v = edges[edgeIndex].to;

    edges[edgeIndex].weight = edges[edgeIndex].originalWeight + extraCost;
    edges[edgeIndex].flooded = true;
    edges[edgeIndex].floodEndTime = GetTime() + durationSeconds;

    graph[u][v] = edges[edgeIndex].weight;
    graph[v][u] = edges[edgeIndex].weight;
}

bool UpdateTemporaryRoadEffects(double currentTime)
{
    bool graphChanged = false;

    for (int i = 0; i < EDGE_COUNT; i++)
    {
        if (!edges[i].blocked && edges[i].flooded && currentTime >= edges[i].floodEndTime)
        {
            int u = edges[i].from;
            int v = edges[i].to;

            edges[i].flooded = false;
            edges[i].floodEndTime = 0.0;
            edges[i].weight = edges[i].originalWeight;

            graph[u][v] = edges[i].weight;
            graph[v][u] = edges[i].weight;
            graphChanged = true;
        }
    }

    return graphChanged;
}

int GetBlockedRoadCount(void)
{
    int count = 0;
    for (int i = 0; i < EDGE_COUNT; i++)
    {
        if (edges[i].blocked)
            count++;
    }
    return count;
}
