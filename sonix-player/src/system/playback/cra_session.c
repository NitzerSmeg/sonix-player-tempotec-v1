#include "cra_session.h"

#include <stdlib.h>
#include <string.h>

static void free_paths(cra_session_t *session) {
	if (!session || !session->paths) {
		return;
	}
	for (size_t i = 0; i < session->track_count; i++) {
		free(session->paths[i]);
	}
	free(session->paths);
	session->paths = NULL;
}

static int copy_current_path(const cra_session_t *session, char *out, size_t out_size) {
	if (!session || !out || out_size == 0 || !session->paths ||
		session->current_index >= session->track_count || !session->paths[session->current_index]) {
		return 0;
	}
	size_t length = strlen(session->paths[session->current_index]);
	if (length + 1 > out_size) {
		return 0;
	}
	memcpy(out, session->paths[session->current_index], length + 1);
	return 1;
}

void cra_session_init(cra_session_t *session) {
	if (session) {
		memset(session, 0, sizeof(*session));
		session->state = CRA_SESSION_IDLE;
	}
}

void cra_session_destroy(cra_session_t *session) {
	if (!session) {
		return;
	}
	free_paths(session);
	memset(session, 0, sizeof(*session));
	session->state = CRA_SESSION_IDLE;
}

cra_session_result_t cra_session_start_on_side(cra_session_t *session, const char *const *paths,
										   size_t track_count, size_t side_a_count,
										   cra_session_side_t side, char *path_out,
										   size_t path_out_size) {
	if (!session || !paths || !path_out || path_out_size == 0 || track_count < 2 ||
		side_a_count == 0 || side_a_count >= track_count ||
		(side != CRA_SESSION_SIDE_A && side != CRA_SESSION_SIDE_B) ||
		(session->state != CRA_SESSION_IDLE && session->state != CRA_SESSION_COMPLETE)) {
		return CRA_SESSION_ERROR;
	}

	char **copy = calloc(track_count, sizeof(*copy));
	if (!copy) {
		return CRA_SESSION_ERROR;
	}
	for (size_t i = 0; i < track_count; i++) {
		if (!paths[i] || !paths[i][0] || strlen(paths[i]) >= CRA_SESSION_PATH_MAX) {
			for (size_t j = 0; j < i; j++) {
				free(copy[j]);
			}
			free(copy);
			return CRA_SESSION_ERROR;
		}
		copy[i] = strdup(paths[i]);
		if (!copy[i]) {
			for (size_t j = 0; j < i; j++) {
				free(copy[j]);
			}
			free(copy);
			return CRA_SESSION_ERROR;
		}
	}

	free_paths(session);
	session->paths = copy;
	session->track_count = track_count;
	session->side_a_count = side_a_count;
	session->current_index = side == CRA_SESSION_SIDE_B ? side_a_count : 0;
	session->state = side == CRA_SESSION_SIDE_B ? CRA_SESSION_PLAYING_SIDE_B : CRA_SESSION_PLAYING_SIDE_A;

	if (!copy_current_path(session, path_out, path_out_size)) {
		cra_session_destroy(session);
		return CRA_SESSION_ERROR;
	}
	return CRA_SESSION_START_TRACK;
}

cra_session_result_t cra_session_start(cra_session_t *session, const char *const *paths,
										size_t track_count, size_t side_a_count,
										char *path_out, size_t path_out_size) {
	return cra_session_start_on_side(session, paths, track_count, side_a_count,
									 CRA_SESSION_SIDE_A, path_out, path_out_size);
}

cra_session_result_t cra_session_track_finished(cra_session_t *session,
												 char *path_out, size_t path_out_size) {
	if (!session || !session->paths ||
		(session->state != CRA_SESSION_PLAYING_SIDE_A && session->state != CRA_SESSION_PLAYING_SIDE_B)) {
		return CRA_SESSION_ERROR;
	}

	if (session->state == CRA_SESSION_PLAYING_SIDE_A) {
		if (session->current_index + 1 >= session->side_a_count) {
			session->state = CRA_SESSION_WAITING_FOR_FLIP;
			return CRA_SESSION_WAIT_FOR_FLIP;
		}
	} else if (session->current_index + 1 >= session->track_count) {
		session->state = CRA_SESSION_COMPLETE;
		return CRA_SESSION_FINISHED;
	}

	session->current_index++;
	if (!copy_current_path(session, path_out, path_out_size)) {
		session->current_index--;
		return CRA_SESSION_ERROR;
	}
	return CRA_SESSION_START_TRACK;
}

cra_session_result_t cra_session_continue(cra_session_t *session, char *path_out,
										  size_t path_out_size) {
	if (!session || !session->paths || session->state != CRA_SESSION_WAITING_FOR_FLIP ||
		!path_out || path_out_size == 0) {
		return CRA_SESSION_ERROR;
	}
	session->current_index = session->side_a_count;
	session->state = CRA_SESSION_PLAYING_SIDE_B;
	if (!copy_current_path(session, path_out, path_out_size)) {
		session->state = CRA_SESSION_WAITING_FOR_FLIP;
		return CRA_SESSION_ERROR;
	}
	return CRA_SESSION_SIDE_B_STARTED;
}

void cra_session_abort(cra_session_t *session) {
	if (!session) {
		return;
	}
	free_paths(session);
	memset(session, 0, sizeof(*session));
	session->state = CRA_SESSION_IDLE;
}

cra_session_state_t cra_session_state(const cra_session_t *session) {
	return session ? session->state : CRA_SESSION_IDLE;
}

size_t cra_session_current_index(const cra_session_t *session) {
	return session ? session->current_index : 0;
}

const char *cra_session_current_path(const cra_session_t *session) {
	if (!session || !session->paths || session->current_index >= session->track_count) {
		return NULL;
	}
	return session->paths[session->current_index];
}
