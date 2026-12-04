#include "../src/system/playback/cra.h"

#include <assert.h>
#include <stdio.h>

static void test_balanced_split(void) {
	const uint32_t durations[] = {600, 600, 600, 600};
	cra_allocation_t out = {0};
	assert(cra_allocate_tracks(durations, 4, 1200, &out) == CRA_ALLOCATE_OK);
	assert(out.side_a_count == 2 && out.side_b_count == 2);
	assert(out.side_a_seconds == 1200 && out.side_b_seconds == 1200);
}

static void test_best_valid_split(void) {
	const uint32_t durations[] = {800, 400, 500, 700};
	cra_allocation_t out = {0};
	assert(cra_allocate_tracks(durations, 4, 1500, &out) == CRA_ALLOCATE_OK);
	assert(out.side_a_count == 2 && out.side_b_count == 2);
	assert(out.side_a_seconds == 1200 && out.side_b_seconds == 1200);
}

static void test_impossible_allocation(void) {
	const uint32_t durations[] = {700, 700, 700};
	cra_allocation_t out = {0};
	assert(cra_allocate_tracks(durations, 3, 1000, &out) == CRA_ALLOCATE_NO_VALID_SPLIT);
}

static void test_earliest_tie(void) {
	const uint32_t durations[] = {10, 10, 10};
	cra_allocation_t out = {0};
	assert(cra_allocate_tracks(durations, 3, 20, &out) == CRA_ALLOCATE_OK);
	assert(out.side_a_count == 1);
	assert(out.side_a_seconds == 10 && out.side_b_seconds == 20);
}

static void test_invalid_input(void) {
	const uint32_t zero[] = {10, 0};
	cra_allocation_t out = {0};
	assert(cra_allocate_tracks(NULL, 2, 50, &out) == CRA_ALLOCATE_INVALID_ARGUMENT);
	assert(cra_allocate_tracks(zero, 2, 50, &out) == CRA_ALLOCATE_INVALID_ARGUMENT);
	assert(cra_allocate_tracks(zero, 1, 50, &out) == CRA_ALLOCATE_INVALID_ARGUMENT);
}

int main(void) {
	test_balanced_split();
	test_best_valid_split();
	test_impossible_allocation();
	test_earliest_tie();
	test_invalid_input();
	puts("CRA allocation tests passed");
	return 0;
}
