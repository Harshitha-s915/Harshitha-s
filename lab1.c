#include <stdio.h> 
#include <stdlib.h> 
typedef struct { 
    int u, v, w;   // edge: u--v with cost w 
} Edge; 
 
typedef struct { 
    int parent; 
    int rank; 
} Subset; 
 
int compareEdges(const void *a, const void *b) { 
    const Edge *e1 = (const Edge *)a; 
    const Edge *e2 = (const Edge *)b; 
    return e1->w - e2->w; // sort by cost ascending 
} 
 
int find(Subset subsets[], int i) { 
    if (subsets[i].parent != i) 
        subsets[i].parent = find(subsets, subsets[i].parent); // path compression 
    return subsets[i].parent; 
} 
 void unite(Subset subsets[], int x, int y) { 
    int rx = find(subsets, x); 
    int ry = find(subsets, y); 
    if (rx == ry) return; 
    // union by rank 
    if (subsets[rx].rank < subsets[ry].rank) { 
        subsets[rx].parent = ry; 
    } else if (subsets[rx].rank > subsets[ry].rank) { 
        subsets[ry].parent = rx; 
    } else { 
        subsets[ry].parent = rx; 
        subsets[rx].rank++; 
    } 
} 
int main() { 
    int V, E; 
    printf("Enter number of nodes (buildings/routers): "); 
    scanf("%d", &V); 
    printf("Enter number of edges (possible cable links): "); 
    scanf("%d", &E); 
    Edge *edges = (Edge *) malloc(E * sizeof(Edge)); 
    if (!edges) { 
        printf("Memory allocation failed.\n"); 
        return 1; 
    } 
    printf("Enter edges in format: u v cost\n"); 
    printf("Note: Use node numbers 0 to %d\n", V - 1); 
    for (int i = 0; i < E; i++) { 
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w); 
    } 
    // Sort edges by weight 
    qsort(edges, E, sizeof(Edge), compareEdges); 
    // Create subsets for Union-Find 
    Subset *subsets = (Subset *)malloc(V * sizeof(Subset)); 
    if (!subsets) { 
        printf("Memory allocation failed.\n"); 
        free(edges); 
        return 1; 
    } 
    for (int i = 0; i < V; i++) { 
        subsets[i].parent = i; 
        subsets[i].rank = 0; 
    } 
    Edge *mst = (Edge *)malloc((V - 1) * sizeof(Edge)); 
    if (!mst) { 
        printf("Memory allocation failed.\n"); 
        free(edges); 
        free(subsets); 
        return 1; 
    } 
    int mstEdges = 0; 
    int totalCost = 0; 
    for (int i = 0; i < E && mstEdges < V - 1; i++) { 
        int u = edges[i].u; 
        int v = edges[i].v; 
        int ru = find(subsets, u); 
        int rv = find(subsets, v); 
        // take edge if it doesn't form a cycle 
        if (ru != rv) { 
            mst[mstEdges++] = edges[i]; 
            totalCost += edges[i].w; 
            unite(subsets, ru, rv); 
        } 
    } 
     if (mstEdges != V - 1) { 
        printf("\nMST not possible: Graph is not connected.\n"); 
    } else { 
        printf("\nMinimum Cost Spanning Tree (Kruskal):\n"); 
        printf("Edge\tCost\n"); 
        for (int i = 0; i < mstEdges; i++) { 
            printf("%d - %d\t%d\n", mst[i].u, mst[i].v, mst[i].w); 
        } 
        printf("Total Minimum Cable Cost = %d\n", totalCost); 
    } 
    free(edges); 
    free(subsets); 
    free(mst); 
    return 0; 
} 
