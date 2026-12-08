"""实验五起始模板：快速排序。

半成品，不是空白模板——输入解析和整体流程已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入是一行未排序的整数数组，逗号分隔。
"""

from plugin_base import Plugin


def quick_sort(arr):
    if len(arr) <= 1:
        return arr

    pivot = arr[0]
    rest = arr[1:]

    # TODO: 把 rest 按跟 pivot 的大小关系分成两部分：left 存小于等于
    # pivot 的元素，right 存大于 pivot 的元素，然后返回
    # quick_sort(left) + [pivot] + quick_sort(right)。
    # 下面这行先占位：不填的话原样返回，顺序不会被排好，但不会死循环
    # 或报错（递归在 len(arr) <= 1 处就停了）。
    return arr


class QuickSortPlugin(Plugin):
    name = "快速排序（待完成）"   # TODO: 改成你自己的插件名
    category = "E5"
    description = "一行输入：未排序的整数数组，逗号分隔，例如 9,5,7,1,3,8,2,4,6。输出升序排序后的数组。"

    def example_input(self):
        return "9,5,7,1,3,8,2,4,6"

    def run(self, text, vis):
        line = text.strip()
        if not line:
            return "输入不能为空"

        arr = [int(x) for x in line.split(",")]
        result = quick_sort(arr)

        if vis:
            vis.draw_bars(result)

        return f"排序结果: {result}"
