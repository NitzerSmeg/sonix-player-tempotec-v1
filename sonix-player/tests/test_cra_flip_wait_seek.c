// The progress slider must not remain a touch target while CRA waits for
// the cassette flip. Exercise the real Now Playing CRA visibility updater and
// LVGL's pointer hit-testing, rather than testing a duplicate visibility rule.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "../src/gui/nowplaying/player.c"

static bool test_cra_active;
static cra_session_state_t test_cra_state;

bool device_state_cra_active(void) {
	return test_cra_active;
}

cra_session_state_t device_state_cra_state(void) {
	return test_cra_state;
}

static lv_point_t pointer_point;
static lv_indev_state_t pointer_state;
static int slider_pressed;
static int slider_released;
static int continue_clicked;

static void pointer_read(lv_indev_t *indev, lv_indev_data_t *data) {
	(void)indev;
	data->point = pointer_point;
	data->state = pointer_state;
}

static void pointer_at(lv_indev_t *indev, int x, int y, lv_indev_state_t state) {
	pointer_point.x = x;
	pointer_point.y = y;
	pointer_state = state;
	lv_indev_read(indev);
}

static void tap(lv_indev_t *indev, int x, int y) {
	pointer_at(indev, x, y, LV_INDEV_STATE_PRESSED);
	lv_tick_inc(10);
	lv_timer_handler();
	pointer_at(indev, x, y, LV_INDEV_STATE_RELEASED);
	lv_tick_inc(10);
	lv_timer_handler();
}

static void slider_touch_cb(lv_event_t *event) {
	switch (lv_event_get_code(event)) {
	case LV_EVENT_PRESSED:
		slider_pressed++;
		break;
	case LV_EVENT_RELEASED:
		slider_released++;
		break;
	default:
		break;
	}
}

static void continue_touch_cb(lv_event_t *event) {
	if (lv_event_get_code(event) == LV_EVENT_CLICKED) continue_clicked++;
}

int main(void) {
	lv_init();
	lv_display_create(240, 320);

	player_screen = lv_screen_active();
	lv_obj_remove_style_all(player_screen);
	lv_obj_set_size(player_screen, 240, 320);

	player_menu = lv_obj_create(player_screen);
	lv_obj_remove_style_all(player_menu);
	lv_obj_set_pos(player_menu, 0, 0);
	lv_obj_set_size(player_menu, 240, 320);
	lv_obj_set_clickable(player_menu, false);

	progress_slider = lv_slider_create(player_menu);
	lv_obj_set_pos(progress_slider, 20, 70);
	lv_obj_set_size(progress_slider, 200, 12);
	lv_slider_set_range(progress_slider, 0, 1000);
	lv_obj_add_event_cb(progress_slider, slider_touch_cb, LV_EVENT_ALL, NULL);

	prev_btn_obj = lv_btn_create(player_menu);
	next_btn_obj = lv_btn_create(player_menu);
	play_btn = lv_btn_create(player_menu);
	cra_continue_btn = lv_btn_create(player_menu);
	lv_obj_set_pos(play_btn, 80, 140);
	lv_obj_set_size(play_btn, 80, 60);
	lv_obj_set_pos(cra_continue_btn, 80, 140);
	lv_obj_set_size(cra_continue_btn, 80, 60);
	lv_obj_add_event_cb(cra_continue_btn, continue_touch_cb, LV_EVENT_CLICKED, NULL);

	lv_indev_t *indev = lv_indev_create();
	lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
	lv_indev_set_read_cb(indev, pointer_read);
	pointer_at(indev, 0, 0, LV_INDEV_STATE_RELEASED);

	// Ordinary playback: the progress bar is visible and touch-seekable.
	test_cra_active = true;
	test_cra_state = CRA_SESSION_PLAYING_SIDE_A;
	update_cra_controls();
	lv_obj_update_layout(player_menu);
	tap(indev, 120, 76);
	assert(slider_pressed == 1);
	assert(slider_released == 1);

	// Flip wait: the progress slider is removed from LVGL hit-testing, while
	// Continue replaces Play/Pause and remains an active touch target.
	test_cra_state = CRA_SESSION_WAITING_FOR_FLIP;
	update_cra_controls();
	lv_obj_update_layout(player_menu);
	int pressed_before_wait = slider_pressed;
	int released_before_wait = slider_released;
	tap(indev, 120, 76);
	assert(slider_pressed == pressed_before_wait);
	assert(slider_released == released_before_wait);
	tap(indev, 120, 170);
	assert(continue_clicked == 1);

	// Side B restores the normal progress indicator and hides Continue again.
	test_cra_state = CRA_SESSION_PLAYING_SIDE_B;
	update_cra_controls();
	lv_obj_update_layout(player_menu);
	tap(indev, 120, 76);
	assert(slider_pressed == pressed_before_wait + 1);
	assert(slider_released == released_before_wait + 1);

	puts("CRA flip-wait seek UI: ok");
	return 0;
}
