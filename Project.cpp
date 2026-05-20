#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int i, j, k, min, u, inf = 10000;
    int graph[17][17] = {
        {0,3,3,8,0,0,0,4,0,9,0,0,0,0,0,0,0},
        {3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {8,0,0,0,9,7,6,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,9,0,0,0,0,0,0,7,0,0,0,0,0,0},
        {0,0,0,7,0,0,3,0,0,0,6,0,0,0,0,0,0},
        {0,0,0,6,0,3,0,4,0,0,5,7,0,0,0,0,0},
        {4,0,0,0,0,0,4,0,3,0,0,4,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,0,5,0,4,3,0,7,0,0},
        {9,0,0,0,0,0,0,0,5,0,0,0,0,0,0,0,0},
        {0,0,0,0,7,6,5,0,0,0,0,4,0,0,0,0,0},
        {0,0,0,0,0,0,7,4,4,0,4,0,0,0,0,3,0},
        {0,0,0,0,0,0,0,0,3,0,0,0,0,2,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,2,0,2,5,0},
        {0,0,0,0,0,0,0,0,7,0,0,0,0,2,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,3,0,5,0,0,2},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0}
    };

    int dist[17][17], prev[17][17], visited[17];
    const char* vertex[17] = {"FRONT_GATE","MBA_BUILDING","DIPLOMA_BUILDING","RIHC","EE_BUILDING","ECE_BUILDING","MECHNICAL_BUILDING","ODSW","CIVIL_BUILDING","OBA","CS_BUILDING","BOSCH_BUILDING","OBA","NBH-1","NHH-2","GIRLS HOSTEL","NBA"};

    // Initialize dist and prev matrices
    for (i = 0; i < 17; i++) {
        for (j = 0; j < 17; j++) {
            if (i == j) {
                dist[i][j] = 0;
            } else if (graph[i][j] != 0) {
                dist[i][j] = graph[i][j];
            } else {
                dist[i][j] = inf;
            }
            prev[i][j] = (graph[i][j] != 0) ? i : -1;
        }
    }

    // Dijkstra's algorithm for each source
    for (k = 0; k < 17; k++) {
        // Reset visited array for each source
        for (i = 0; i < 17; i++) visited[i] = 0;

        dist[k][k] = 0;

        for (i = 0; i < 17; i++) {
            min = inf;
            u = -1;

            // Find the unvisited vertex with the smallest distance
            for (j = 0; j < 17; j++) {
                if (!visited[j] && dist[k][j] < min) {
                    min = dist[k][j];
                    u = j;
                }
            }

            if (u == -1)
                break;
            visited[u] = 1;

            // Update distances for neighbors of u
            for (j = 0; j < 17; j++) {
                if (graph[u][j] && !visited[j] && dist[k][u] + graph[u][j] < dist[k][j]) {
                    dist[k][j] = dist[k][u] + graph[u][j];
                    prev[k][j] = u;
                }
            }
        }
    }

    // Define the fixed source as "FRONT GATE"
    int srcIdx = 0;  // Index for "FRONT GATE"

    // Prompt user for the target location
    char target[50];
    int tgtIdx = -1;

    printf("Enter destination location: ");
    scanf("%49s", target);

    // Find index of target
    for (i = 0; i < 17; i++) {
        if (strcmp(vertex[i], target) == 0) {
            tgtIdx = i;
            break;
        }
    }

    if (tgtIdx == -1) {
        printf("Target not found.\n");
        return 1;
    }

    // Print the shortest path from source to target
    printf("Shortest path from FRONT GATE to %s: ", target);
    int path[17], path_length = 0;
    for (i = tgtIdx; i != -1; i = prev[srcIdx][i]) {
        path[path_length++] = i;
    }

    for (i = path_length - 1; i >= 0; i--) {
        printf("%s -> ", vertex[path[i]]);
    }
    printf("\nDistance: %d meters\n", dist[srcIdx][tgtIdx]);

    return 0;
}
