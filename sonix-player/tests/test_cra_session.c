#include "../src/system/playback/cra_session.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_manual_flip_sequence(void) {
	const char *paths[] = {"/music/01.flac", "/music/02.flac", "/music/03.flac", "/music/04.flac"};
	cra_session_t session;
	char path[CRA_SESSION_PATH_MAX];
	cra_session_init(&session);

	assert(cra_session_start(&session, paths, 4, 2, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, paths[0]) == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, paths[1]) == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_WAIT_FOR_FLIP);
	assert(cra_session_state(&session) == CRA_SESSION_WAITING_FOR_FLIP);
	assert(cra_session_current_index(&session) == 1);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_ERROR);
	assert(cra_session_continue(&session, path, sizeof(path)) == CRA_SESSION_SIDE_B_STARTED);
	assert(strcmp(path, paths[2]) == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, paths[3]) == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_FINISHED);
	assert(cra_session_state(&session) == CRA_SESSION_COMPLETE);
	cra_session_destroy(&session);
}

static void test_continue_only_at_boundary(void) {
	const char *paths[] = {"A1", "B1"};
	cra_session_t session;
	char path[CRA_SESSION_PATH_MAX];
	cra_session_init(&session);
	assert(cra_session_start(&session, paths, 2, 1, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(cra_session_continue(&session, path, sizeof(path)) == CRA_SESSION_ERROR);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_WAIT_FOR_FLIP);
	assert(cra_session_continue(&session, path, sizeof(path)) == CRA_SESSION_SIDE_B_STARTED);
	assert(strcmp(path, "B1") == 0);
	cra_session_abort(&session);
	assert(cra_session_state(&session) == CRA_SESSION_IDLE);
}

static void test_explicit_side_restart(void) {
	const char *paths[] = {"A1", "A2", "B1", "B2"};
	cra_session_t session;
	char path[CRA_SESSION_PATH_MAX];
	cra_session_init(&session);

	assert(cra_session_start_on_side(&session, paths, 4, 2, CRA_SESSION_SIDE_A,
									 path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, "A1") == 0);
	cra_session_abort(&session);

	assert(cra_session_start_on_side(&session, paths, 4, 2, CRA_SESSION_SIDE_B,
									 path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, "B1") == 0);
	assert(cra_session_state(&session) == CRA_SESSION_PLAYING_SIDE_B);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, "B2") == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_FINISHED);
	assert(cra_session_state(&session) == CRA_SESSION_COMPLETE);
	cra_session_destroy(&session);
}

static void test_validation_and_reuse(void) {
	const char *bad_paths[] = {"A1", ""};
	const char *good_paths[] = {"A1", "B1"};
	const char *rollback_paths[] = {"A1", "A2", "B1"};
	cra_session_t session;
	char tiny[1];
	char path[CRA_SESSION_PATH_MAX];
	cra_session_init(&session);
	assert(cra_session_start(&session, bad_paths, 2, 1, path, sizeof(path)) == CRA_SESSION_ERROR);
	assert(cra_session_start(&session, good_paths, 2, 1, tiny, sizeof(tiny)) == CRA_SESSION_ERROR);
	assert(cra_session_state(&session) == CRA_SESSION_IDLE);
	assert(cra_session_start(&session, rollback_paths, 3, 2, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(cra_session_start(&session, good_paths, 2, 1, path, sizeof(path)) == CRA_SESSION_ERROR);
	assert(cra_session_track_finished(&session, tiny, sizeof(tiny)) == CRA_SESSION_ERROR);
	assert(cra_session_current_index(&session) == 0);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(strcmp(path, "A2") == 0);
	cra_session_abort(&session);
	assert(cra_session_start(&session, good_paths, 2, 1, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	cra_session_destroy(&session);
}

int main(void) {
	test_manual_flip_sequence();
	test_continue_only_at_boundary();
	test_explicit_side_restart();
	test_validation_and_reuse();
	puts("CRA session tests passed");
	return 0;
}
