#ifndef __DIJKSTRA_H
#define __DIJKSTRA_H

#include "stdint.h"

#define MAZE_WIDTH 8
#define MAZE_HEIGHT 8

#define WALL 1
#define PATH 0

// Represents a point/node in the maze
typedef struct {
    int x;
    int y;
} Point;

// Represents the state of a node during pathfinding
typedef struct {
    Point point;     // Node coordinates
    int distance;    // Distance from the start node
    Point parent;    // Parent node in the path
    int visited;     // Visited flag
} Node;

/* Visualization callback invoked after important solver state changes. */
typedef void (*Dijkstra_Visual_Callback)(Node node_map[MAZE_HEIGHT][MAZE_WIDTH]);

/**
 * @brief Solves the maze using Dijkstra's algorithm.
 * 
 * @param maze A pointer to the 8x8 maze grid.
 * @param start The starting point.
 * @param end The ending point.
 * @param path A pointer to an array of Points to store the resulting path.
 * @param callback A function pointer to be called for visualization updates.
 * @return The length of the path found, or -1 if no path exists.
 */
int Dijkstra_Solve(uint8_t maze[MAZE_HEIGHT][MAZE_WIDTH], Point start, Point end, Point* path, Dijkstra_Visual_Callback callback);

#endif /* __DIJKSTRA_H */ 
