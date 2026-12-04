#include "cra.h"

#include <stddef.h>
#include <stdint.h>

cra_allocate_status_t cra_allocate_tracks(const uint32_t *durations_seconds, size_t track_count,
										  uint32_t side_capacity_seconds, cra_allocation_t *out) {
	if (!durations_seconds || !out || track_count < 2 || side_capacity_seconds == 0) {
		return CRA_ALLOCATE_INVALID_ARGUMENT;
	}

	uint64_t total = 0;
	for (size_t i = 0; i < track_count; i++) {
		if (durations_seconds[i] == 0 || UINT64_MAX - total < durations_seconds[i]) {
			return CRA_ALLOCATE_INVALID_ARGUMENT;
		}
		total += durations_seconds[i];
	}

	uint64_t side_a = 0;
	uint64_t best_difference = UINT64_MAX;
	cra_allocation_t best = {0};
	int found = 0;

	// A split at i places [0, i) on Side A and [i, count) on Side B.
	// Both sides must contain at least one complete track. Strictly-less
	// comparison keeps the earliest split when candidates tie.
	for (size_t i = 1; i < track_count; i++) {
		side_a += durations_seconds[i - 1];
		uint64_t side_b = total - side_a;
		if (side_a > side_capacity_seconds || side_b > side_capacity_seconds) {
			continue;
		}
		uint64_t difference = side_a > side_b ? side_a - side_b : side_b - side_a;
		if (!found || difference < best_difference) {
			best_difference = difference;
			best.side_a_count = i;
			best.side_b_count = track_count - i;
			best.side_a_seconds = side_a;
			best.side_b_seconds = side_b;
			found = 1;
		}
	}

	if (!found) {
		return CRA_ALLOCATE_NO_VALID_SPLIT;
	}
	*out = best;
	return CRA_ALLOCATE_OK;
}
