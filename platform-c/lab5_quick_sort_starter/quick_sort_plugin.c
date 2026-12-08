/*
 * 实验五起始模板：快速排序。
 *
 * 半成品，不是空白模板——输入解析、分区框架和整体流程已经搭好，核心
 * 算法逻辑（标 TODO 的地方）留给你自己实现。复制整个目录到 plugins/
 * 下改个名字，照着 TODO 填完就行。
 *
 * 输入是一行未排序的整数数组，逗号分隔。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plugin.h"
#include "visual.h"

#define MAX_N 256

/* 以 arr[right] 为基准（pivot）做一轮分区，已经搭好框架，TODO 在
 * 循环体里。分区结束后 pivot 会被放到它最终该在的位置，返回这个
 * 位置的下标。
 */
static int partition(int *arr, int left, int right) {
    int pivot = arr[right];
    int index = left;
    (void)pivot; /* 填完 TODO 后会用到，先引用一下避免未使用警告 */

    for (int i = left; i < right; i++) {
        /* TODO: 如果 arr[i] <= pivot，把 arr[i] 和 arr[index] 交换
         * （用一个临时变量），然后 index++。
         */
    }

    int tmp = arr[index];
    arr[index] = arr[right];
    arr[right] = tmp;
    return index;
}

static void quick_sort(int *arr, int left, int right) {
    if (left >= right) {
        return;
    }
    int p = partition(arr, left, right);
    quick_sort(arr, left, p - 1);
    quick_sort(arr, p + 1, right);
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

    if (n > 0) {
        quick_sort(arr, 0, n - 1);
        vis_draw_bars(arr, n);
    }

    printf("排序结果: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

static const PluginInfo info = {
    .name = "快速排序（待完成）",   /* TODO: 改成你自己的插件名 */
    .category = "E5",
    .description = "一行输入：未排序的整数数组，逗号分隔。输出升序排序后的数组。",
    .run = run,
};

static void __attribute__((constructor)) register_self(void) {
    plugin_register(&info);
}
