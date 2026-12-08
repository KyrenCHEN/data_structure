/*
 * 实验五起始模板：选择排序。
 *
 * 半成品，不是空白模板——输入解析和整体流程已经搭好，核心算法逻辑
 * （标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/ 下改个
 * 名字，照着 TODO 填完就行。
 *
 * 输入是一行未排序的整数数组，逗号分隔。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_N 256

static void selection_sort(int *arr, int n) {
    (void)arr; /* 填完 TODO 后会用到，先引用一下避免未使用警告 */
    for (int i = 0; i < n; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            /* TODO: 如果 arr[j] 比 arr[min_idx] 更小，更新 min_idx = j。 */
        }
        /* TODO: 把 arr[i] 和 arr[min_idx] 交换（用一个临时变量）。 */
        (void)min_idx;
    }
}

static void run(void) {
    char line[1024];
    printf("请输入未排序的整数数组，逗号分隔: ");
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

    selection_sort(arr, n);

    if (n > 0) {
        vis_draw_bars(arr, n);
    }

    printf("排序结果: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

static const PluginInfo info = {
    .name = "选择排序（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E5",
    .description = "一行输入：未排序的整数数组，逗号分隔。输出升序排序后的数组。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
