#include "dijkstra.h"
#include <stdint.h>
#include <limits.h>

// Node array for pathfinding, used by the algorithm
static Node node_map[MAZE_HEIGHT][MAZE_WIDTH];
// Open list for nodes to be evaluated
static Node open_list[MAZE_WIDTH * MAZE_HEIGHT];
//待处理节点集合，使用数组实现优先队列
static int open_list_size = 0;

// Helper function to find the node with the minimum distance in the open list
static int find_min_dist_index() {
    int min_dist = INT_MAX;
    int min_index = -1;
    int i;
    for (i = 0; i < open_list_size; i++) {
        if (open_list[i].distance < min_dist) {
            min_dist = open_list[i].distance;
            min_index = i;
        }
    }
    return min_index;
}//辅助函数：在开放列表中找到距离最小的结点并返回索引

// Helper function to remove a node from the open list by its index
static void remove_from_open_list(int index) {
    int i;
    for (i = index; i < open_list_size - 1; i++) {
        open_list[i] = open_list[i + 1];
    }
    open_list_size--;
}//通过向前移动后续元素，从指定位置删除结点

int Dijkstra_Solve(uint8_t maze[MAZE_HEIGHT][MAZE_WIDTH], Point start, Point end, Point* path, Dijkstra_Visual_Callback callback)
{
    int y, x, i, j, k, l;
    int dr[] = {-1, 1, 0, 0}; // 
    int dc[] = {0, 0, -1, 1}; // 方向数组
	Node current_node;
	int current_index;
	int new_y, new_x;
	int found;
	static Node temp_map[MAZE_HEIGHT][MAZE_WIDTH];
	int path_len;
	Point temp;
	Point p;

    // 1. Initialize all nodes
    for (y = 0; y < MAZE_HEIGHT; y++) {
        for (x = 0; x < MAZE_WIDTH; x++) {
            node_map[y][x].point.x = x;
            node_map[y][x].point.y = y;
            node_map[y][x].distance = INT_MAX;
            node_map[y][x].visited = 0;
            node_map[y][x].parent.x = -1;
            node_map[y][x].parent.y = -1;
        }
    }

    // Initialize start node
	open_list_size = 0;
    node_map[start.y][start.x].distance = 0;
    open_list[open_list_size++] = node_map[start.y][start.x];

    // 2. Main loop
    while (open_list_size > 0) {
        current_index = find_min_dist_index();
        current_node = open_list[current_index];
        remove_from_open_list(current_index);

        node_map[current_node.point.y][current_node.point.x].visited = 1; // 已处理过，对应出队
        
        // Visualization callback
        if (callback) {
            //复制当前结点地图状态          
            for(k=0; k<MAZE_HEIGHT; k++) for(l=0; l<MAZE_WIDTH; l++) temp_map[k][l] = node_map[k][l];

            for(k=0; k<open_list_size; k++) {
                temp_map[open_list[k].point.y][open_list[k].point.x].visited = 3; // 3 for "in open list"
            }
            temp_map[current_node.point.y][current_node.point.x].visited = 4; // 4 for "currently processing"
            callback(temp_map);
        }

        if (current_node.point.x == end.x && current_node.point.y == end.y) {
            path_len = 0;
            temp = end;
            //沿父亲节点回溯到起点
            while (temp.x != -1) {
                path[path_len++] = temp;
                temp = node_map[temp.y][temp.x].parent;
            }
            //reverse反转路径 从起点到终点
            for(i = 0; i < path_len / 2; i++) {
                p = path[i];
                path[i] = path[path_len - 1 - i];
                path[path_len - 1 - i] = p;
            }

            for(i = 0; i < path_len; i++) {
                node_map[path[i].y][path[i].x].visited = 2; // 2 for "final path"
            }
            if (callback) callback(node_map);
            return path_len;
        }

        for (i = 0; i < 4; i++) {
            new_y = current_node.point.y + dr[i];
            new_x = current_node.point.x + dc[i];

            if (new_x >= 0 && new_x < MAZE_WIDTH && new_y >= 0 && new_y < MAZE_HEIGHT &&
                !node_map[new_y][new_x].visited && maze[new_y][new_x] == PATH) 
            {
                //松弛操作
                if (current_node.distance + 1 < node_map[new_y][new_x].distance) {
                    node_map[new_y][new_x].distance = current_node.distance + 1;
                    node_map[new_y][new_x].parent = current_node.point;
                    
                    found = 0;
                    for(j=0; j<open_list_size; j++) {
                        if(open_list[j].point.x == new_x && open_list[j].point.y == new_y) {
                            open_list[j] = node_map[new_y][new_x];
                            found = 1;
                            break;
                        }
                    }
                    if(!found) {
                        open_list[open_list_size++] = node_map[new_y][new_x];
                    }
                }
            }
        }
    }

    return -1; // No path found
}
