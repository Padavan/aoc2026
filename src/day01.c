#include "day01.h"
#include "base.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    u16* items;
    u16 size;
} Numbers;

typedef struct {
    u16* keys;
    u16* values;
    u16 size;
} NumberMap;

void sort_map(NumberMap* map)
{
    for (int i = 0; i < map->size - 1; i++) {
        for (int j = 0; j < map->size - i - 1; j++) {
            if (map->values[j] < map->values[j + 1]) {
                int tmp_v = map->values[j];
                int tmp_k = map->keys[j];
                map->values[j] = map->values[j + 1];
                map->keys[j] = map->keys[j + 1];
                map->values[j + 1] = tmp_v;
                map->keys[j + 1] = tmp_k;
            }
        }
    }
}

void mapping_and_sorting(Numbers* ids)
{
    NumberMap map = {
        .keys = malloc(sizeof(u16) * ids->size),
        .values = malloc(sizeof(u16) * ids->size),
        .size = 0,
    };

    for (int i = 0; i < ids->size; i++) {
        u16 current = ids->items[i];

        bool is_key_exist = false;
        for (int j = 0; j < map.size; j++) {
            if (current == map.keys[j]) {
                is_key_exist = true;
                map.values[j] = map.values[j] + 1;
            }
        }

        if (is_key_exist == false) {
            map.keys[map.size] = current;
            map.values[map.size] = 1;
            map.size++;
        }
    }

    sort_map(&map);

    assert(map.keys[0] && map.keys[1] && map.keys[2]);
    u64 result1 = map.keys[0] * map.keys[1] * map.keys[2];

    u64 result2 = map.keys[map.size - 1] * map.keys[map.size - 2] * map.keys[map.size - 3];

    printf("\tPart 1: %lu\n", result1);
    printf("\tPart 2: %lu\n", result2);

    free(map.keys);
    free(map.values);
}

void run_day01(void)
{
    printf("--- Day 1: Dusty Shed ---\n");
    char inputpath[] = "./input/day01.txt";

    TextLines text_lines = {
        .items = (String8*)malloc(sizeof(String8) * MAX_LINES),
        .size = 0,
    };

    readfile(inputpath, &text_lines);

    Numbers ids = {
        .items = malloc(sizeof(u16) * MAX_LINES),
        .size = 0,
    };
    for (int i = 0; i < text_lines.size; i++) {
        char* c_str = str8_to_cstr(text_lines.items[i]);

        ids.items[i] = atoi(c_str);
        ids.size++;
        free(c_str);
    }

    mapping_and_sorting(&ids);

    free(ids.items);
    for (int i = 0; i < text_lines.size; i++) {
        free(text_lines.items[i].str);
    }
    free(text_lines.items);
}
