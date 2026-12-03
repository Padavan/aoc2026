#include "base.h"
#include "day02.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} TreePoint;

typedef struct {
    TreePoint* items;
    int size;
} TreePointList;

int check_point(TextLines* text_lines, u64 row, u64 col)
{
    u64 max_row = text_lines->size - 1;
    u64 max_col = text_lines->items[row].size - 1;

    if ((row == text_lines->size - 1) || (col == text_lines->items[0].size - 1)) {
        return 0;
    }

    int count = 0;
    for (u64 c = col + 1; c < text_lines->items[row].size; c++) {
        if (text_lines->items[row].str[c] == '#') {
            u64 diff = c - col;
            if ((row + diff <= max_row) && (col + diff <= max_col) && (text_lines->items[row + diff].str[col] == '#') && (text_lines->items[row + diff].str[col + diff] == '#')) {
                count++;
            }
        }
    }
    return count;
}

int check_point_rotated(TextLines* text_lines, u64 r1, u64 c1)
{
    u64 max_row = text_lines->size - 1;
    u64 max_col = text_lines->items[r1].size - 1;

    if ((r1 == text_lines->size - 1) || (c1 == text_lines->items[0].size - 1)) {
        return 0;
    }

    int count = 0;
    for (u64 r2 = r1; r2 < text_lines->size; r2++) {
        for (u64 c2 = c1 + 1; c2 < text_lines->items[r1].size; c2++) {

            if (text_lines->items[r2].str[c2] == '#') {
                u64 diff_x = c2 - c1;
                u64 diff_y = r2 - r1;
                u64 r3 = r2 + diff_x;
                u64 c3 = c2 - diff_y;
                u64 r4 = r1 + diff_x;
                u64 c4 = c1 - diff_y;
                if ((r3 <= max_row) && (0 <= r3) && (c3 <= max_col) && (0 <= c3) && (r4 <= max_row) && (0 <= r4) && (c4 <= max_col) && (0 <= c4) && (text_lines->items[r3].str[c3] == '#') && (text_lines->items[r4].str[c4] == '#')) {
                    count++;
                }
            }
        }
    }
    return count;
}

struct ResultTuple {
    int part1;
    int part2;
    char grade;
};

struct ResultTuple check_squares(TextLines* text_lines)
{
    int result1 = 0;
    int result2 = 0;

    for (u64 row = 0; row < text_lines->size; row++) {
        for (u64 col = 0; col < text_lines->items[row].size; col++) {
            if (text_lines->items[row].str[col] == '#') {
                // printf("POINT: %lu, %lu\n", row, col);
                int add1 = check_point(text_lines, row, col);
                int add2 = check_point_rotated(text_lines, row, col);
                result1 = result1 + add1;
                result2 = result2 + add2;
            }
        }
    }

    struct ResultTuple result = { .part1 = result1, .part2 = result2 };
    return result;
}

void run_day03(void)
{
    printf("--- Day 3: Foggy Forest ---\n");
    char inputpath[] = "./input/day03.txt";

    TextLines text_lines = {
        .items = (String8*)malloc(sizeof(String8) * MAX_LINES),
        .size = 0,
    };

    readfile(inputpath, &text_lines);

    assert(text_lines.size > 0);

    int count = 0;
    for (u64 row = 0; row < text_lines.size; row++) {
        for (u64 col = 0; col < text_lines.items[row].size; col++) {
            if (text_lines.items[row].str[col] == '#') {
                count++;
            }
        }
    }

    TreePointList list = {
        .items = malloc(sizeof(TreePoint) * count),
        .size = 0,
    };
    for (u64 row = 0; row < text_lines.size; row++) {
        for (u64 col = 0; col < text_lines.items[row].size; col++) {
            if (text_lines.items[row].str[col] == '#') {
                TreePoint point = {
                    .row = row,
                    .col = col,
                };
                list.items[list.size] = point;
                list.size++;
            }
        }
    }

    struct ResultTuple result = check_squares(&text_lines);
    printf("\tPart 1: %d\n", result.part1);
    printf("\tPart 1: %d\n", result.part2);

    free(list.items);
    for (int i = 0; i < text_lines.size; i++) {
        free(text_lines.items[i].str);
    }
    free(text_lines.items);
}
