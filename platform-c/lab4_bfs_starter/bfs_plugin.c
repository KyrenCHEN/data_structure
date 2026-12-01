/*
 * 实验四起始模板：图的广度优先遍历（BFS）。
 *
 * 半成品，不是空白模板——建图这部分骨架已经搭好，核心算法逻辑
 * （标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个
 * 名字，照着 TODO 填完就行。
 *
 * 输入第一行是起始顶点，后面每行一条边，逗号分隔，比如 A,B，表示 A 和 B
 * 之间有一条无向边。边输入完之后按回车交一个空行结束（直接 EOF/Ctrl+D
 * 也可以）。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_VERTICES 32
#define MAX_EDGES 64
#define MAX_NAME 16

typedef struct {
    char name[MAX_NAME];
    char neighbors[MAX_VERTICES][MAX_NAME];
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

/* 加一条无向边，两个方向的邻居列表都要追加，已经写好，不用改。 */
static void add_edge(const char *a, const char *b) {
    int ia = find_or_add_vertex(a);
    int ib = find_or_add_vertex(b);
    strncpy(vertices[ia].neighbors[vertices[ia].neighbor_count++], b, MAX_NAME - 1);
    strncpy(vertices[ib].neighbors[vertices[ib].neighbor_count++], a, MAX_NAME - 1);

    strncpy(edge_a[edge_count], a, MAX_NAME - 1);
    strncpy(edge_b[edge_count], b, MAX_NAME - 1);
    edge_count++;
}

static int visited[MAX_VERTICES];
static char order[MAX_VERTICES][MAX_NAME];
static int order_count;

/* TODO: 标准的队列 BFS。用一个大小为 MAX_VERTICES 的数组当队列，起点
 * 先入队并标记 visited。每次从队头取出一个顶点下标，存进
 * order[order_count++]，再按 vertices[idx].neighbors 里的顺序处理
 * 每个邻居：查到邻居下标，没被 visited 就标记 visited、入队，直到
 * 队列空了为止。
 */
static void bfs(int start_idx) {
    (void)start_idx;
}

static void run(void) {
    vertex_count = 0;
    edge_count = 0;
    order_count = 0;
    memset(visited, 0, sizeof(visited));

    char line[256];
    printf("请输入起始顶点: ");
    if (!fgets(line, sizeof(line), stdin)) {
        printf("读取失败\n");
        return;
    }
    line[strcspn(line, "\n")] = '\0';
    int start_idx = find_or_add_vertex(line);

    printf("请输入边，每行一条（例如 A,B），输入完按空行结束:\n");
    while (edge_count < MAX_EDGES && fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }
        char *comma = strchr(line, ',');
        if (!comma) {
            printf("格式不对：%s\n", line);
            continue;
        }
        *comma = '\0';
        add_edge(line, comma + 1);
    }

    bfs(start_idx);

    if (edge_count > 0) {
        const char *pa[MAX_EDGES];
        const char *pb[MAX_EDGES];
        for (int i = 0; i < edge_count; i++) {
            pa[i] = edge_a[i];
            pb[i] = edge_b[i];
        }
        vis_draw_graph_edges(pa, pb, edge_count);
    }

    printf("BFS 遍历顺序: ");
    for (int i = 0; i < order_count; i++) {
        printf("%s ", order[i]);
    }
    printf("\n");
}

static const PluginInfo info = {
    .name = "图的广度优先遍历（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E4",
    .description = "第一行起始顶点，后面每行一条边 A,B，空行结束。"
                   "访问相邻顶点按边表里第一次出现的顺序处理。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
