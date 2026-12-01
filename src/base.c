#include "base.h"
#include <assert.h>

int MAX_LINES = 3000;
int MAX_CHARS = 3000;

char* str8_to_cstr(String8 s)
{
    char* result = (char*)malloc(s.size + 1);
    memcpy(result, s.str, s.size);
    result[s.size] = 0;
    return result;
}

void readfile(char* filepath, TextLines* text_lines)
{
    FILE* fp;
    fp = fopen(filepath, "r");
    char ch;
    String8 tmp = {
        .str = (char*)malloc(sizeof(char) * MAX_CHARS),
        .size = 0
    };

    do {
        ch = fgetc(fp);
        if (ch == '\n') {
            // allocate line to add
            assert(tmp.size > 0);
            String8 line = {
                .str = (char*)malloc(sizeof(char) * (tmp.size + 1)),
                .size = tmp.size,
            };
            memcpy(line.str, tmp.str, tmp.size);

            // reset tmp collector
            tmp.size = 0;

            // add item to list
            text_lines->items[text_lines->size].str = line.str;
            text_lines->items[text_lines->size].size = line.size;
            text_lines->size++;
        } else {
            tmp.str[tmp.size] = ch;
            tmp.size++;
        }
    } while (ch != EOF);

    free(tmp.str);
    fclose(fp);
}
