#include "day02.h"
#include "base.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int get_n(char c)
{
    switch (c) {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        printf("Error parsing instructions: %c\n", c);
        exit(EXIT_FAILURE);
    }
};

int travel_by_instruction(String8* instructions)
{
    int current = 0;
    int distance = 0;
    for (int i = 0; i < instructions->size; i++) {

        int n = get_n(instructions->str[i]);

        int diff;
        if (current >= n) {
            diff = 6 + n - current;
        } else {
            diff = n - current;
        }
        distance = distance + diff;
        current = n;
    }

    return distance;
}

int travel_with_rearangement(String8* instructions)
{
    int map[6] = { 0 };
    int steps = 0;
    for (int i = 0; i < instructions->size; i++) {
        int n = get_n(instructions->str[i]);
        map[n] = map[n] + 1;
        steps++;
    }

    int current = 0;
    int distance = 0;

    while (steps > 0) {
        for (int i = 0; i < 6; i++) {

            int candidate = (6 + current - i) % 6;
            int map_value = map[candidate];
            if (map_value > 0) {
                int diff;
                if (current >= candidate) {
                    diff = 6 + candidate - current;
                } else {
                    diff = candidate - current;
                }
                map[candidate] = map[candidate] - 1;
                distance = distance + diff;
                current = candidate;
                break;
            }
        }

        steps--;
    }

    return distance;
}

void run_day02(void)
{
    printf("--- Day 2: Fulminating Farmland ---\n");
    char inputpath[] = "./input/day02.txt";

    TextLines text_lines = {
        .items = (String8*)malloc(sizeof(String8) * MAX_LINES),
        .size = 0,
    };

    readfile(inputpath, &text_lines);

    assert(text_lines.size > 0);

    printf("\tPart 1: %d\n", travel_by_instruction(&text_lines.items[0]));
    printf("\tPart 2: %d\n", travel_with_rearangement(&text_lines.items[0]));

    for (int i = 0; i < text_lines.size; i++) {
        free(text_lines.items[i].str);
    }
    free(text_lines.items);
}
