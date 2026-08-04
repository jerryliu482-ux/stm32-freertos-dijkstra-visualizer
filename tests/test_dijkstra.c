#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "dijkstra.h"

static int callback_count;

static void count_callback(Node node_map[MAZE_HEIGHT][MAZE_WIDTH])
{
    (void)node_map;
    callback_count++;
}

static void test_original_maze(void)
{
    uint8_t maze[MAZE_HEIGHT][MAZE_WIDTH] = {
        {0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 0},
        {0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    };
    Point path[MAZE_WIDTH * MAZE_HEIGHT];
    Point start = {0, 0};
    Point end = {7, 7};
    int path_len;

    callback_count = 0;
    path_len = Dijkstra_Solve(maze, start, end, path, count_callback);

    assert(path_len == 15);
    assert(path[0].x == start.x && path[0].y == start.y);
    assert(path[path_len - 1].x == end.x && path[path_len - 1].y == end.y);
    assert(callback_count > 0);
}

static void test_no_path(void)
{
    uint8_t maze[MAZE_HEIGHT][MAZE_WIDTH] = {0};
    Point path[MAZE_WIDTH * MAZE_HEIGHT];
    Point start = {0, 0};
    Point end = {7, 7};
    int i;

    for (i = 0; i < MAZE_WIDTH; i++) {
        maze[1][i] = WALL;
    }

    assert(Dijkstra_Solve(maze, start, end, path, NULL) == -1);
}

static void test_start_equals_end(void)
{
    uint8_t maze[MAZE_HEIGHT][MAZE_WIDTH] = {0};
    Point path[MAZE_WIDTH * MAZE_HEIGHT];
    Point start = {3, 4};
    int path_len = Dijkstra_Solve(maze, start, start, path, NULL);

    assert(path_len == 1);
    assert(path[0].x == start.x && path[0].y == start.y);
}

int main(void)
{
    test_original_maze();
    test_no_path();
    test_start_equals_end();
    puts("All Dijkstra host tests passed.");
    return 0;
}
