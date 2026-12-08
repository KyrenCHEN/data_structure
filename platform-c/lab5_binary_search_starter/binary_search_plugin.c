/*
 * 实验五起始模板：二分查找。
 *
 * 半成品，不是空白模板——输入解析和整体流程已经搭好，核心算法逻辑
 * （标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个
 * 名字，照着 TODO 填完就行。
 *
 * 输入第一行是一个已按升序排列的数组，逗号分隔；第二行是待查找的
 * 目标值。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_N 256

/* TODO: 标准的二分查找。维护 left=0、right=n-1 两个边界，每轮算出
 * mid=(left+right)/2，比较 arr[mid] 和 target：相等就返回 mid；
 * arr[mid] 比 target 小就把 left 移到 mid+1；arr[mid] 比 target 大
 * 就把 right 移到 mid-1；left > right 时还没找到，跳出循环返回 -1。
 * 下面这行先占位：不填的话永远返回没找到，不会死循环。
 */
static int binary_search(const int *arr, int n, int target) {
    (void)arr;
    (void)n;
    (void)target;
    return -1;
}

static void run(void) {
    char line[1024];
    printf("请输入已按升序排列的数组，逗号分隔: ");
    if (!fgets(line, sizeof(line), stdin)) {
        printf("读取失败\n");
        return;
    }

    int arr[MAX_N];
    int n = 0;
    char *tok = strtok(line, ",\n");
    while (tok && n < MAX_N) {
        arr[n++] = atoi(tok);
        tok = strtok(NULL, ",\n");
    }

    char target_line[64];
    printf("请输入待查找的目标值: ");
    if (!fgets(target_line, sizeof(target_line), stdin)) {
        printf("读取失败\n");
        return;
    }
    int target = atoi(target_line);

    int idx = binary_search(arr, n, target);

    if (n > 0) {
        vis_draw_array(arr, n, idx);
    }

    if (idx >= 0) {
        printf("下标 %d\n", idx);
    } else {
        printf("未找到\n");
    }
}

static const PluginInfo info = {
    .name = "二分查找（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E5",
    .description = "第一行已按升序排列的数组，逗号分隔；第二行待查找的目标值。"
                   "输出目标值所在下标，不存在就输出未找到。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
