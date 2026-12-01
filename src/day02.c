#include "day02.h"
#include "base.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void run_day02(void)
{
    printf("--- Day 2: ????? ---\n");
    char inputpath[] = "./input/day02.txt";

    TextLines text_lines = {
        .items = (String8*)malloc(sizeof(String8) * MAX_LINES),
        .size = 0,
    };

    readfile(inputpath, &text_lines);

    for (int i = 0; i < text_lines.size; i++) {
        free(text_lines.items[i].str);
    }
    free(text_lines.items);
}
