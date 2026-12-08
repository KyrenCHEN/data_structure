"""实验五起始模板：二分查找。

半成品，不是空白模板——输入解析和整体流程已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入第一行是一个已按升序排列的数组，逗号分隔；第二行是待查找的目标值。
"""

from plugin_base import Plugin


def binary_search(arr, target):
    # TODO: 标准的二分查找。维护 left=0、right=len(arr)-1 两个边界，
    # 每轮算出 mid=(left+right)//2，比较 arr[mid] 和 target：相等就
    # 返回 mid；arr[mid] 比 target 小就把 left 移到 mid+1；arr[mid]
    # 比 target 大就把 right 移到 mid-1；left > right 时还没找到，
    # 跳出循环返回 -1。
    # 下面这行先占位：不填的话永远返回没找到，不会死循环。
    return -1


class BinarySearchPlugin(Plugin):
    name = "二分查找（待完成）"   # TODO: 改成你自己的插件名
    category = "E5"
    description = (
        "第一行是已按升序排列的数组，逗号分隔；第二行是待查找的目标值。"
        "输出目标值所在下标（从 0 开始），不存在就输出未找到。"
    )

    def example_input(self):
        return "2,5,8,12,16,23,38,45,56,72,91\n23"

    def run(self, text, vis):
        lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
        if len(lines) != 2:
            return "需要两行：第一行有序数组，第二行待查找的目标值"

        arr = [int(x) for x in lines[0].split(",")] if lines[0] else []
        target = int(lines[1])

        idx = binary_search(arr, target)

        if vis and arr:
            vis.draw_array(arr, highlight=({idx} if idx >= 0 else set()))

        if idx >= 0:
            return f"下标 {idx}"
        return "未找到"
