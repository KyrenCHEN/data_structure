/*
 * 实验四起始模板：Dijkstra 单源最短路径。
 *
 * 半成品，不是空白模板——建图这部分骨架已经搭好，核心算法逻辑
 * （标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个
 * 名字，照着 TODO 填完就行。
 *
 * 输入第一行是起始顶点，后面每行一条带权边，逗号分隔，比如 A,B,4，表示
 * A 和 B 之间有一条无向边，权值是 4（正整数）。边输入完之后按回车交
 * 一个空行结束（直接 EOF/Ctrl+D 也可以）。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_VERTICES 32
#define MAX_EDGES 64
#define MAX_NAME 16
#define INF (1 << 30)

typedef struct {
    char name[MAX_NAME];
    int neighbor_idx[MAX_VERTICES];
    int neighbor_w[MAX_VERTICES];
    int neighbor_count;
} Vertex;

static Vertex vertices[MAX_VERTICES];
static int vertex_count;

static char edge_a[MAX_EDGES][MAX_NAME];
static char edge_b[MAX_EDGES][MAX_NAME];
static int edge_count;

/* 找到顶点在 vertices 里的下标，没有就新建一个，已经写好，不用改。 */
static int find_or_add_vertex(const char *name) {
    for (int i = 0; i < vertex_count; i++) {
        if (strcmp(vertices[i].name, name) == 0) {
            return i;
        }
    }
    strncpy(vertices[vertex_count].name, name, MAX_NAME - 1);
    vertices[vertex_count].name[MAX_NAME - 1] = '\0';
    vertices[vertex_count].neighbor_count = 0;
    return vertex_count++;
}

/* 加一条带权无向边，两个方向的邻居列表都要追加，已经写好，不用改。 */
static void add_edge(const char *a, const char *b, int w) {
    int ia = find_or_add_vertex(a);
    int ib = find_or_add_vertex(b);
    vertices[ia].neighbor_idx[vertices[ia].neighbor_count] = ib;
    vertices[ia].neighbor_w[vertices[ia].neighbor_count] = w;
    vertices[ia].neighbor_count++;
    vertices[ib].neighbor_idx[vertices[ib].neighbor_count] = ia;
    vertices[ib].neighbor_w[vertices[ib].neighbor_count] = w;
    vertices[ib].neighbor_count++;

    strncpy(edge_a[edge_count], a, MAX_NAME - 1);
    strncpy(edge_b[edge_count], b, MAX_NAME - 1);
    edge_count++;
}

static int dist[MAX_VERTICES];
static int visited[MAX_VERTICES];

/* TODO: Dijkstra 主循环。vertex_count 个顶点最多跑 vertex_count 轮：
 * 每轮从还没 visited 的顶点里找出 dist 最小的那个 u（如果剩下的全是
 * INF，说明都不可达了，直接 break 结束整个函数）；把 visited[u] 标成 1；
 * 遍历 vertices[u].neighbor_idx/neighbor_w，如果
 * dist[u] + neighbor_w[i] < dist[neighbor_idx[i]] 就更新后者。
 * 下面这个循环体先留空，不填的话直接跑满 vertex_count 轮什么都不做，
 * 不会死循环，但 dist 也不会被更新。
 */
static void dijkstra(int start_idx) {
    dist[start_idx] = 0;
    for (int iter = 0; iter < vertex_count; iter++) {
        (void)iter;
    }
}

static void run(void) {
    vertex_count = 0;
    edge_count = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    char line[256];
    printf("请输入起始顶点: ");
    if (!fgets(line, sizeof(line), stdin)) {
        printf("读取失败\n");
        return;
    }
    line[strcspn(line, "\n")] = '\0';
    int start_idx = find_or_add_vertex(line);

    printf("请输入带权边，每行一条（例如 A,B,4），输入完按空行结束:\n");
    while (edge_count < MAX_EDGES && fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }
        char *comma1 = strchr(line, ',');
        char *comma2 = comma1 ? strchr(comma1 + 1, ',') : NULL;
        if (!comma1 || !comma2) {
            printf("格式不对：%s\n", line);
            continue;
        }
        *comma1 = '\0';
        *comma2 = '\0';
        add_edge(line, comma1 + 1, atoi(comma2 + 1));
    }

    dijkstra(start_idx);

    if (edge_count > 0) {
        const char *pa[MAX_EDGES];
        const char *pb[MAX_EDGES];
        for (int i = 0; i < edge_count; i++) {
            pa[i] = edge_a[i];
            pb[i] = edge_b[i];
        }
        vis_draw_graph_edges(pa, pb, edge_count);
    }

    for (int i = 0; i < vertex_count; i++) {
        if (dist[i] >= INF) {
            printf("%s: 不可达\n", vertices[i].name);
        } else {
            printf("%s: %d\n", vertices[i].name, dist[i]);
        }
    }
}

static const PluginInfo info = {
    .name = "Dijkstra 最短路径（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E4",
    .description = "第一行起始顶点，后面每行一条带权边 A,B,权值，空行结束。"
                   "输出起点到每个顶点的最短距离，不可达的顶点要标出来。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
