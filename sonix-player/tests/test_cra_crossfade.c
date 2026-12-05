// Host regression tests for CRA's audio-engine crossfade exclusion.
// Include the production translation unit so the test can exercise the real
// static final-commit boundary without constructing an ALSA playback device.
// The power manager header is only an unrelated LVGL dependency of audio.c;
// this harness does not compile or exercise the UI/device power subsystem.
#define POWER_H
#include "../src/system/audio/audio.c"
#include "../src/system/playback/cra_session.c"

#include <assert.h>
#include <stdio.h>

// xfade_close() is exercised with an unopened decoder in this test. The
// production decoder is intentionally not linked into this focused harness.
void decoder_close(decoder_t *dec) { (void)dec; }
void subsonicstream_cancel(void) {}

static void test_enable_atomically_discards_staged_and_pending(void) {
	pthread_mutex_lock(&audio_mutex);
	snprintf(staged_xfade_path, sizeof(staged_xfade_path), "%s", "/music/old-next.flac");
	staged_xfade_rg_q15 = 24000;
	snprintf(xfade_handoff_path, sizeof(xfade_handoff_path), "%s", "/music/old-handoff.flac");
	xfade_handoff_pending = true;
	pthread_mutex_unlock(&audio_mutex);

	audio_set_cra_crossfade_excluded(true);
	assert(cra_crossfade_excluded);
	assert(staged_xfade_path[0] == '\0');
	assert(staged_xfade_rg_q15 == 32768);
	assert(!xfade_handoff_pending);
	assert(xfade_handoff_path[0] == '\0');

	audio_stage_crossfade_next("/music/must-ignore.flac", 30000);
	assert(staged_xfade_path[0] == '\0');
}

static void test_inflight_commit_is_rejected_after_gate(void) {
	xfade_incoming_t incoming = {0};
	incoming.open = true;
	incoming.frames_consumed = 128;
	snprintf(incoming.path, sizeof(incoming.path), "%s", "/music/in-flight.flac");

	// Model the race: the audio thread has already opened/read the incoming
	// decoder, then the UI enables CRA before the final commit boundary.
	audio_set_cra_crossfade_excluded(true);
	assert(!xfade_commit_handoff(&incoming));
	assert(!incoming.open);
	assert(!xfade_handoff_pending);
	assert(current_filepath[0] == '\0');
}

static void test_delayed_handoff_is_discarded_while_excluded(void) {
	pthread_mutex_lock(&audio_mutex);
	snprintf(xfade_handoff_path, sizeof(xfade_handoff_path), "%s", "/music/stale.flac");
	xfade_handoff_pending = true;
	pthread_mutex_unlock(&audio_mutex);

	char path[512] = {0};
	assert(!audio_take_crossfade_handoff(path, sizeof(path)));
	assert(path[0] == '\0');
	assert(!xfade_handoff_pending);
	assert(xfade_handoff_path[0] == '\0');
}

static void test_mixer_respects_gate_without_changing_fade_preferences(void) {
	fade_enabled = true;
	fade_mode = AUDIO_FADE_CROSSFADE;
	fade_secs = 4;
	audio_set_cra_crossfade_excluded(true);
	assert(!xfade_should_allow(120.0, false, 1.0));
	audio_set_cra_crossfade_excluded(false);
	assert(xfade_should_allow(120.0, false, 1.0));
	assert(fade_enabled);
	assert(fade_mode == AUDIO_FADE_CROSSFADE);
	assert(fade_secs == 4);
}

static void test_cra_session_keeps_gate_through_flip_and_releases_on_exit(void) {
	const char *paths[] = {"/music/a.flac", "/music/b.flac", "/music/c.flac"};
	char path[CRA_SESSION_PATH_MAX];
	cra_session_t session = {0};
	assert(cra_session_start(&session, paths, 3, 1, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	audio_set_cra_crossfade_excluded(true);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_WAIT_FOR_FLIP);
	assert(cra_session_state(&session) == CRA_SESSION_WAITING_FOR_FLIP);
	assert(cra_crossfade_excluded);
	assert(cra_session_continue(&session, path, sizeof(path)) == CRA_SESSION_SIDE_B_STARTED);
	assert(cra_crossfade_excluded);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	assert(cra_crossfade_excluded);
	assert(cra_session_track_finished(&session, path, sizeof(path)) == CRA_SESSION_FINISHED);
	cra_session_destroy(&session);
	audio_set_cra_crossfade_excluded(false);
	assert(!cra_crossfade_excluded);

	assert(cra_session_start(&session, paths, 3, 1, path, sizeof(path)) == CRA_SESSION_START_TRACK);
	audio_set_cra_crossfade_excluded(true);
	cra_session_abort(&session);
	audio_set_cra_crossfade_excluded(false);
	assert(!cra_crossfade_excluded);
}


static void test_storage_removal_stops_before_releasing_gate(void) {
	xfade_incoming_t incoming = {0};
	incoming.open = true;
	incoming.frames_consumed = 96;
	snprintf(incoming.path, sizeof(incoming.path), "%s", "/music/storage-gone-next.flac");

	int previous_command = audio_command;

	// Mirror the production CRA storage-removal ordering: the exclusion stays
	// active until audio_stop() has published AUDIO_CMD_STOP under audio_mutex.
	audio_set_cra_crossfade_excluded(true);
	assert(cra_crossfade_excluded);
	audio_stop();
	assert(audio_command == AUDIO_CMD_STOP);
	audio_set_cra_crossfade_excluded(false);

	// Even after the gate is released, the in-flight commit cannot cross the
	// established STOP command boundary or publish an ordinary handoff.
	assert(!xfade_commit_handoff(&incoming));
	assert(!incoming.open);
	assert(!xfade_handoff_pending);
	assert(xfade_handoff_path[0] == '\0');

	// Keep this test isolated from the following ordinary-mode test.
	pthread_mutex_lock(&audio_mutex);
	audio_command = previous_command;
	pthread_mutex_unlock(&audio_mutex);
}

static void test_release_restores_ordinary_crossfade(void) {
	audio_set_cra_crossfade_excluded(false);
	assert(!cra_crossfade_excluded);
	audio_stage_crossfade_next("/music/ordinary-next.flac", 28000);
	assert(strcmp(staged_xfade_path, "/music/ordinary-next.flac") == 0);

	xfade_incoming_t incoming = {0};
	incoming.open = true;
	incoming.frames_consumed = 64;
	snprintf(incoming.path, sizeof(incoming.path), "%s", "/music/ordinary-next.flac");
	assert(xfade_commit_handoff(&incoming));
	assert(xfade_handoff_pending);
	char path[512] = {0};
	assert(audio_take_crossfade_handoff(path, sizeof(path)));
	assert(strcmp(path, "/music/ordinary-next.flac") == 0);
	xfade_close(&xfade_carry);
}

int main(void) {
	test_enable_atomically_discards_staged_and_pending();
	test_inflight_commit_is_rejected_after_gate();
	test_delayed_handoff_is_discarded_while_excluded();
	test_mixer_respects_gate_without_changing_fade_preferences();
	test_cra_session_keeps_gate_through_flip_and_releases_on_exit();
	test_storage_removal_stops_before_releasing_gate();
	test_release_restores_ordinary_crossfade();
	puts("CRA crossfade exclusion tests passed");
	return 0;
}
