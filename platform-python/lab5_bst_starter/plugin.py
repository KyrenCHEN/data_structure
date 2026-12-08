"""实验五起始模板：二叉排序树（BST）的构建与查找。

半成品，不是空白模板——节点结构和整体流程已经搭好，核心算法逻辑
（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个名字，
照着 TODO 填完就行。

输入第一行是插入序列，逗号分隔，按给定顺序依次插入，比如
50,30,70,20,40,60,80；第二行是待查找的值。
"""

from plugin_base import Plugin


class BSTNode:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None


def insert(root, val):
    # TODO: 标准的二叉排序树插入。root 为 None 时直接返回一个新的
    # BSTNode(val)；否则比较 val 和 root.val，val 更小就递归插入左子树
    # （root.left = insert(root.left, val)），val 更大就递归插入右子树
    # （root.right = insert(root.right, val)），最后返回 root。
    # 下面这行先占位：不填的话树建不出来，但不会报错或死循环。
    return root


def search(root, val):
    # TODO: 标准的二叉排序树查找。维护一个比较次数计数器，每比较一次
    # 加一；root 为 None 说明没找到，返回 (False, 当前比较次数)；
    # val == root.val 说明找到了，返回 (True, 比较次数)；val 更小就
    # 递归查左子树，val 更大就递归查右子树。
    # 下面这行先占位：不填的话永远返回没找到。
    return False, 0


class BSTPlugin(Plugin):
    name = "二叉排序树构建与查找（待完成）"   # TODO: 改成你自己的插件名
    category = "E5"
    description = (
        "第一行是插入序列，逗号分隔，按顺序依次插入，例如 50,30,70,20,40,60,80；"
        "第二行是待查找的值。输出是否找到，以及经过的比较次数。"
    )

    def example_input(self):
        return "50,30,70,20,40,60,80\n60"

    def run(self, text, vis):
        lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
        if len(lines) != 2:
            return "需要两行：第一行插入序列，第二行待查找的值"

        values = [int(x) for x in lines[0].split(",")]
        target = int(lines[1])

        root = None
        for v in values:
            root = insert(root, v)

        found, comparisons = search(root, target)

        if vis:
            vis.draw_array(values)

        if found:
            return f"找到 {target}，比较 {comparisons} 次"
        return f"没找到 {target}，比较 {comparisons} 次"
