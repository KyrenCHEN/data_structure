"""实验五起始模板：插入排序。

半成品，不是空白模板——输入解析和循环框架已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入是一行未排序的整数数组，逗号分隔。
"""

from plugin_base import Plugin


def insertion_sort(arr):
    for i in range(1, len(arr)):
        key = arr[i]
        j = i
        for _ in range(i):  # j 最多减到 0，所以最多循环 i 次，一定会结束
            if j <= 0 or arr[j - 1] <= key:
                break
            # TODO: 把 arr[j - 1] 后移一位到 arr[j]（arr[j] = arr[j - 1]），
            # 然后 j -= 1。
            pass
        arr[j] = key
    return arr


class InsertionSortPlugin(Plugin):
    name = "插入排序（待完成）"   # TODO: 改成你自己的插件名
    category = "E5"
    description = "一行输入：未排序的整数数组，逗号分隔，例如 5,3,8,1,9,2。输出升序排序后的数组。"

    def example_input(self):
        return "5,3,8,1,9,2"

    def run(self, text, vis):
        line = text.strip()
        if not line:
            return "输入不能为空"

        arr = [int(x) for x in line.split(",")]
        result = insertion_sort(arr)

        if vis:
            vis.draw_bars(result)

        return f"排序结果: {result}"
