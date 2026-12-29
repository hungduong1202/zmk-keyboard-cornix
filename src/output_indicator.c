/*
 * SPDX-License-Identifier: MIT
 *
 * Shows on the connectivity LED which output the keyboard is typing to:
 *   USB       - steady white while the keyboard is in use
 *   Bluetooth - zmk-rgbled-widget's own profile color, shown briefly
 *
 * zmk-rgbled-widget leaves the LED dark for USB on WS2812 strips, even with
 * CONFIG_RGBLED_WIDGET_CONN_SHOW_USB=y, so USB is handled here.
 */

#include <zephyr/kernel.h>

#include <zmk/activity.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/events/endpoint_changed.h>

#include <zmk_rgbled_widget/widget.h>

/* Let the widget finish its own update for the same event first. */
#define UPDATE_DELAY_MS 100
/* The widget's boot sequence (battery, then connectivity) ends before this. */
#define BOOT_DELAY_MS 3000

static bool showing_usb;

static void output_indicator_update(struct k_work *work) {
    ARG_UNUSED(work);

    /* The widget turns the LEDs off when idle; we run again on wake-up. */
    if (zmk_activity_get_state() != ZMK_ACTIVITY_ACTIVE) {
        return;
    }

    if (zmk_endpoint_get_selected().transport == ZMK_TRANSPORT_USB) {
        ws2812_clear_led(CONFIG_RGBLED_WIDGET_CONN_LED_INDEX);
        ws2812_set_status_led(STATUS_CONNECTIVITY, WS2812_COLOR_WHITE, 0, true);
        showing_usb = true;
    } else if (showing_usb) {
        /* Clear first, or the widget would restore white after its blink. */
        ws2812_clear_led(CONFIG_RGBLED_WIDGET_CONN_LED_INDEX);
        showing_usb = false;
        indicate_connectivity();
    }
}

static K_WORK_DELAYABLE_DEFINE(output_indicator_work, output_indicator_update);

static int output_indicator_listener(const zmk_event_t *eh) {
    ARG_UNUSED(eh);

    int64_t delay_ms = MAX(UPDATE_DELAY_MS, BOOT_DELAY_MS - k_uptime_get());
    k_work_reschedule(&output_indicator_work, K_MSEC(delay_ms));
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(output_indicator, output_indicator_listener);
ZMK_SUBSCRIPTION(output_indicator, zmk_endpoint_changed);
ZMK_SUBSCRIPTION(output_indicator, zmk_activity_state_changed);
