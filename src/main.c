#include <assert.h>
#include <stdio.h>
#include <unistd.h>

#include "day01.h"
#include "day02.h"
#include "day03.h"

int main(void)
{
    printf("=========================================================\n");
    printf("Advent of Code\n");
    printf("\t\t $year=2026; \n");
    printf("=========================================================\n");

    run_day01();
    run_day02();
    run_day03();

    printf("=========================================================\n");

    return 0;
}
