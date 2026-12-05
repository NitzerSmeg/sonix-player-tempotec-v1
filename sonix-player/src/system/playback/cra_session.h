#ifndef CRA_SESSION_H
#define CRA_SESSION_H

#include <stddef.h>

#define CRA_SESSION_PATH_MAX 512

typedef enum {
	CRA_SESSION_IDLE = 0,
	CRA_SESSION_PLAYING_SIDE_A,
	CRA_SESSION_WAITING_FOR_FLIP,
	CRA_SESSION_PLAYING_SIDE_B,
	CRA_SESSION_COMPLETE
} cra_session_state_t;

typedef enum {
	CRA_SESSION_ERROR = -1,
	CRA_SESSION_NO_ACTION = 0,
	CRA_SESSION_START_TRACK,
	CRA_SESSION_WAIT_FOR_FLIP,
	CRA_SESSION_FINISHED,
	CRA_SESSION_SIDE_B_STARTED
} cra_session_result_t;

typedef enum {
	CRA_SESSION_SIDE_A = 0,
	CRA_SESSION_SIDE_B
} cra_session_side_t;

// Owns a private copy of the planned paths. It never changes the player's
// playlist or queue.
typedef struct {
	char **paths;
	size_t track_count;
	size_t side_a_count;
	size_t current_index;
	cra_session_state_t state;
} cra_session_t;

void cra_session_init(cra_session_t *session);
void cra_session_destroy(cra_session_t *session);

// Starts Side A at its first track. Requires 1 <= side_a_count < track_count.
// On success, copies the first path to path_out.
cra_session_result_t cra_session_start(cra_session_t *session, const char *const *paths,
										size_t track_count, size_t side_a_count,
										char *path_out, size_t path_out_size);

// Starts explicitly on either side. Side B begins at side_a_count and retains
// normal Side B completion semantics; it does not replay or auto-transition Side A.
cra_session_result_t cra_session_start_on_side(cra_session_t *session, const char *const *paths,
										   size_t track_count, size_t side_a_count,
										   cra_session_side_t side, char *path_out,
										   size_t path_out_size);

// Called exactly once when the current CRA track reaches natural EOF.
// Returns the next track, the persistent flip-wait state, or completion.
cra_session_result_t cra_session_track_finished(cra_session_t *session,
												 char *path_out, size_t path_out_size);

// The only operation that crosses the Side A boundary. Normal Play/Pause must
// never call this. Starts the first Side B track and copies its path out.
cra_session_result_t cra_session_continue(cra_session_t *session, char *path_out,
										  size_t path_out_size);

void cra_session_abort(cra_session_t *session);
cra_session_state_t cra_session_state(const cra_session_t *session);
size_t cra_session_current_index(const cra_session_t *session);
const char *cra_session_current_path(const cra_session_t *session);

#endif
