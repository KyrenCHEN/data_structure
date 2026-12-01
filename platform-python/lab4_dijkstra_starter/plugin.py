"""实验四起始模板：Dijkstra 单源最短路径。

半成品，不是空白模板——建图这部分骨架已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入第一行是起始顶点，后面每行一条带权边，逗号分隔，比如 A,B,4，表示
A 和 B 之间有一条无向边，权值是 4（正整数）。
"""

from plugin_base import Plugin

INF = float("inf")


def build_weighted_graph(edge_lines, start):
    """按带权边列表建邻接表，已经写好，不用改。
    graph：{顶点名: [(邻居名, 权值), ...]}，无向图所以两个方向都要加。
    order：顶点第一次出现的顺序，起点排第一个，方便结果按固定顺序输出。
    """
    graph = {start: []}
    order = [start]
    seen = {start}
    for line in edge_lines:
        a, b, w = [x.strip() for x in line.split(",")]
        w = int(w)
        graph.setdefault(a, [])
        graph.setdefault(b, [])
        graph[a].append((b, w))
        graph[b].append((a, w))
        for v in (a, b):
            if v not in seen:
                seen.add(v)
                order.append(v)
    return graph, order


class DijkstraPlugin(Plugin):
    name = "Dijkstra 最短路径（待完成）"   # TODO: 改成你自己的插件名
    category = "E4"
    description = (
        "第一行是起始顶点，后面每行一条带权边，逗号分隔，比如 A,B,4。"
        "输出起点到每个顶点的最短距离，不可达的顶点要标出来，不能崩溃。"
    )

    def example_input(self):
        return "A\nA,B,4\nA,C,1\nC,B,2\nB,D,5\nC,D,8\nC,E,10\nD,E,2\nD,F,6\nE,F,3"

    def run(self, text, vis):
        lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
        if not lines:
            return "输入不能为空"

        start = lines[0]
        graph, order = build_weighted_graph(lines[1:], start)

        dist = {v: INF for v in order}
        dist[start] = 0
        visited = set()

        for _ in range(len(order)):
            # TODO: 从还没 visited 的顶点里找出 dist 最小的那个 u（如果剩下
            # 的全是 INF，说明都不可达了，直接 break）；把 u 加进 visited；
            # 遍历 graph[u] 里的每个 (v, w)，如果 dist[u] + w < dist[v] 就
            # 更新 dist[v] = dist[u] + w。
            # 下面这行先占位：不填逻辑的话循环直接退出，不会死循环。
            break

        if vis:
            edges = [tuple(line.split(",")[:2]) for line in lines[1:]]
            edges = [(a.strip(), b.strip()) for a, b in edges]
            vis.draw_graph(order, edges, highlight_nodes=visited)

        results = []
        for v in order:
            d = dist[v]
            results.append(f"{v}: {'不可达' if d == INF else d}")
        return "\n".join(results)
