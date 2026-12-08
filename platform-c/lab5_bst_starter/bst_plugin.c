/*
 * 实验五起始模板：二叉排序树（BST）的构建与查找。
 *
 * 半成品，不是空白模板——节点结构和整体流程已经搭好，核心算法逻辑
 * （标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个
 * 名字，照着 TODO 填完就行。
 *
 * 输入第一行是插入序列，逗号分隔，按给定顺序依次插入，比如
 * 50,30,70,20,40,60,80；第二行是待查找的值。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_NODES 256

typedef struct BSTNode {
    int val;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

static BSTNode arena[MAX_NODES];
static int node_count;

static BSTNode *new_node(int val) {
    BSTNode *n = &arena[node_count++];
    n->val = val;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* TODO: 标准的二叉排序树插入。root 为 NULL 时返回 new_node(val)；
 * 否则比较 val 和 root->val，val 更小就递归插入左子树
 * （root->left = insert(root->left, val)），val 更大就递归插入右
 * 子树（root->right = insert(root->right, val)），最后返回 root。
 * 下面这行先占位：不填的话树建不出来，但不会报错或死循环。
 */
static BSTNode *insert(BSTNode *root, int val) {
    (void)val;
    (void)new_node; /* 填完 TODO 后会用到，先引用一下避免未使用警告 */
    return root;
}

/* TODO: 标准的二叉排序树查找。*comparisons 每比较一次就加一；root 为
 * NULL 说明没找到，返回 0；val == root->val 说明找到了，返回 1；
 * val 更小就递归查左子树，val 更大就递归查右子树。
 * 下面这行先占位：不填的话永远返回没找到。
 */
static int search(BSTNode *root, int val, int *comparisons) {
    (void)root;
    (void)val;
    (void)comparisons;
    return 0;
}

static void run(void) {
    node_count = 0;

    char line[1024];
    printf("请输入插入序列，逗号分隔（例如 50,30,70,20,40,60,80）: ");
    if (!fgets(line, sizeof(line), stdin)) {
        printf("读取失败\n");
        return;
    }

    BSTNode *root = NULL;
    char *tok = strtok(line, ",\n");
    while (tok) {
        root = insert(root, atoi(tok));
        tok = strtok(NULL, ",\n");
    }

    char target_line[64];
    printf("请输入待查找的值: ");
    if (!fgets(target_line, sizeof(target_line), stdin)) {
        printf("读取失败\n");
        return;
    }
    int target = atoi(target_line);

    int comparisons = 0;
    int found = search(root, target, &comparisons);

    if (found) {
        printf("找到 %d，比较 %d 次\n", target, comparisons);
    } else {
        printf("没找到 %d，比较 %d 次\n", target, comparisons);
    }
}

static const PluginInfo info = {
    .name = "二叉排序树构建与查找（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E5",
    .description = "第一行插入序列，逗号分隔；第二行待查找的值。"
                   "输出是否找到，以及比较次数。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
