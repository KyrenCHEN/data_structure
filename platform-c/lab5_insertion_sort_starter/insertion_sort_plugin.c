/*
 * 实验五起始模板：插入排序。
 *
 * 半成品，不是空白模板——输入解析和循环框架已经搭好，核心算法逻辑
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

static void insertion_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i;
        for (int k = 0; k < i; k++) { /* j 最多减到 0，最多循环 i 次，一定会结束 */
            if (j <= 0 || arr[j - 1] <= key) {
                break;
            }
            /* TODO: 把 arr[j - 1] 后移一位到 arr[j]（arr[j] = arr[j - 1]），
             * 然后 j -= 1。
             */
        }
        arr[j] = key;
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

    insertion_sort(arr, n);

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
    .name = "插入排序（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E5",
    .description = "一行输入：未排序的整数数组，逗号分隔。输出升序排序后的数组。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
