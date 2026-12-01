"""实验四起始模板：图的深度优先遍历（DFS）。

半成品，不是空白模板——建图这部分骨架已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入第一行是起始顶点，后面每行一条边，逗号分隔，比如 A,B，表示 A 和 B
之间有一条无向边。
"""

from plugin_base import Plugin


def build_graph(edge_lines):
    """按边列表建邻接表，已经写好，不用改。
    每个顶点的邻居列表按边出现的顺序追加，无向图所以两个方向都要加。
    返回一个 dict：{顶点名: [邻居名, ...]}。
    """
    graph = {}
    for line in edge_lines:
        a, b = [x.strip() for x in line.split(",")]
        graph.setdefault(a, [])
        graph.setdefault(b, [])
        graph[a].append(b)
        graph[b].append(a)
    return graph


class DFSPlugin(Plugin):
    name = "图的深度优先遍历（待完成）"   # TODO: 改成你自己的插件名
    category = "E4"
    description = (
        "第一行是起始顶点，后面每行一条边，逗号分隔，比如 A,B。"
        "访问相邻顶点时按它们在边表里第一次出现的顺序处理。"
    )

    def example_input(self):
        return "A\nA,B\nA,C\nB,D\nC,D\nC,E\nE,F"

    def run(self, text, vis):
        lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
        if not lines:
            return "输入不能为空"

        start = lines[0]
        graph = build_graph(lines[1:])
        graph.setdefault(start, [])

        visited = []
        self._dfs(graph, start, set(), visited)

        if vis:
            nodes = list(graph.keys())
            edges = [(a, b) for a in graph for b in graph[a]]
            vis.draw_graph(nodes, edges, highlight_nodes=visited)

        return f"DFS 遍历顺序: {visited}"

    def _dfs(self, graph, node, seen, order):
        # TODO: 标准的递归 DFS——把 node 加进 seen 和 order，然后按
        # graph[node] 里的顺序遍历每个邻居，邻居不在 seen 里就递归调用
        # self._dfs(graph, neighbor, seen, order)。
        pass
