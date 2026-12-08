"""实验五起始模板：选择排序。

半成品，不是空白模板——输入解析和整体流程已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入是一行未排序的整数数组，逗号分隔。
"""

from plugin_base import Plugin


def selection_sort(arr):
    n = len(arr)
    for i in range(n):
        min_idx = i
        for j in range(i + 1, n):
            # TODO: 如果 arr[j] 比 arr[min_idx] 更小，更新 min_idx = j。
            pass
        # TODO: 把 arr[i] 和 arr[min_idx] 交换（提示：
        # arr[i], arr[min_idx] = arr[min_idx], arr[i]）。
    return arr


class SelectionSortPlugin(Plugin):
    name = "选择排序（待完成）"   # TODO: 改成你自己的插件名
    category = "E5"
    description = "一行输入：未排序的整数数组，逗号分隔，例如 5,3,8,1,9,2。输出升序排序后的数组。"

    def example_input(self):
        return "5,3,8,1,9,2"

    def run(self, text, vis):
        line = text.strip()
        if not line:
            return "输入不能为空"

        arr = [int(x) for x in line.split(",")]
        result = selection_sort(arr)

        if vis:
            vis.draw_bars(result)

        return f"排序结果: {result}"
