#include <check.h>
#include <stdbool.h>
#include "../src/day02.h"

START_TEST(travel_by_instruction_check) {
	String8 instructions1 = {
		.str = "obbvb",
		.size = 5
	};

	String8 instructions2 = {
		.str = "roygbv",
		.size = 6
	};

	String8 instructions3 = {
		.str = "vbgyor",
		.size = 6
	};

	String8 instructions4 = {
		.str = "vvvvvv",
		.size = 6
	};

	ck_assert(travel_by_instruction(&instructions1) == 16);
	ck_assert(travel_by_instruction(&instructions2) == 11);
	ck_assert(travel_by_instruction(&instructions3) == 30);
	ck_assert(travel_by_instruction(&instructions4) == 35);
}
END_TEST



TCase *make_day02_case(void) {
  TCase * tc = tcase_create("Day02");

  tcase_add_test(tc, travel_by_instruction_check);

  return tc;
}
