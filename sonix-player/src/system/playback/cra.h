#ifndef CRA_H
#define CRA_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
	CRA_ALLOCATE_OK = 0,
	CRA_ALLOCATE_INVALID_ARGUMENT,
	CRA_ALLOCATE_NO_VALID_SPLIT
} cra_allocate_status_t;

typedef struct {
	size_t side_a_count;
	size_t side_b_count;
	uint64_t side_a_seconds;
	uint64_t side_b_seconds;
} cra_allocation_t;

// Finds the contiguous split that best balances the two cassette sides.
// Every track must have a positive, already-rounded-up duration in seconds.
// Both sides must contain at least one complete track and fit within
// side_capacity_seconds. The input order is never changed.
cra_allocate_status_t cra_allocate_tracks(const uint32_t *durations_seconds, size_t track_count,
										  uint32_t side_capacity_seconds, cra_allocation_t *out);

#endif
