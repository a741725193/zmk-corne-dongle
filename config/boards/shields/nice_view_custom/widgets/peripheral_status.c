/*
 * Peripheral-half nice!view screen: Hammerbeam 1-bit art slideshow plus a
 * compact battery / split-link status block.
 *
 * Ported to ZMK 4.1 / LVGL 9 from gpeye/hammerbeam-slideshow. The original
 * drew the status into a rotated 68x68 canvas; LVGL 9 dropped that canvas
 * transform API, so the status is drawn as plain objects over the art.
 *
 * Copyright (c) 2023 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>
#include <zephyr/random/random.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/battery.h>
#include <zmk/display.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/split/bluetooth/peripheral.h>
#include <zmk/events/split_peripheral_status_changed.h>
#include <zmk/usb.h>

#include "peripheral_status.h"

#define ART_COUNT 30

extern const lv_image_dsc_t hammerbeam1;
extern const lv_image_dsc_t hammerbeam2;
extern const lv_image_dsc_t hammerbeam3;
extern const lv_image_dsc_t hammerbeam4;
extern const lv_image_dsc_t hammerbeam5;
extern const lv_image_dsc_t hammerbeam6;
extern const lv_image_dsc_t hammerbeam7;
extern const lv_image_dsc_t hammerbeam8;
extern const lv_image_dsc_t hammerbeam9;
extern const lv_image_dsc_t hammerbeam10;
extern const lv_image_dsc_t hammerbeam11;
extern const lv_image_dsc_t hammerbeam12;
extern const lv_image_dsc_t hammerbeam13;
extern const lv_image_dsc_t hammerbeam14;
extern const lv_image_dsc_t hammerbeam15;
extern const lv_image_dsc_t hammerbeam16;
extern const lv_image_dsc_t hammerbeam17;
extern const lv_image_dsc_t hammerbeam18;
extern const lv_image_dsc_t hammerbeam19;
extern const lv_image_dsc_t hammerbeam20;
extern const lv_image_dsc_t hammerbeam21;
extern const lv_image_dsc_t hammerbeam22;
extern const lv_image_dsc_t hammerbeam23;
extern const lv_image_dsc_t hammerbeam24;
extern const lv_image_dsc_t hammerbeam25;
extern const lv_image_dsc_t hammerbeam26;
extern const lv_image_dsc_t hammerbeam27;
extern const lv_image_dsc_t hammerbeam28;
extern const lv_image_dsc_t hammerbeam29;
extern const lv_image_dsc_t hammerbeam30;

static const lv_image_dsc_t *anim_imgs[ART_COUNT] = {
    &hammerbeam1,  &hammerbeam2,  &hammerbeam3,  &hammerbeam4,  &hammerbeam5,
    &hammerbeam6,  &hammerbeam7,  &hammerbeam8,  &hammerbeam9,  &hammerbeam10,
    &hammerbeam11, &hammerbeam12, &hammerbeam13, &hammerbeam14, &hammerbeam15,
    &hammerbeam16, &hammerbeam17, &hammerbeam18, &hammerbeam19, &hammerbeam20,
    &hammerbeam21, &hammerbeam22, &hammerbeam23, &hammerbeam24, &hammerbeam25,
    &hammerbeam26, &hammerbeam27, &hammerbeam28, &hammerbeam29, &hammerbeam30,
};

#if IS_ENABLED(CONFIG_NICE_VIEW_WIDGET_INVERTED)
#define NV_BG lv_color_black()
#define NV_FG lv_color_white()
#else
#define NV_BG lv_color_white()
#define NV_FG lv_color_black()
#endif

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

struct peripheral_status_state {
    bool connected;
};

static void redraw(struct zmk_widget_status *widget) {
    uint8_t pct = widget->state.battery;

    if (pct > 100) {
        pct = 100;
    }

    lv_obj_set_width(widget->fill, (pct * 14) / 100);
    lv_label_set_text_fmt(widget->pct, "%u%%", pct);
    lv_label_set_text(widget->link, widget->state.connected ? "BT" : "X");
}

static void set_battery_status(struct zmk_widget_status *widget,
                               struct battery_status_state state) {
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
    widget->state.charging = state.usb_present;
#endif
    widget->state.battery = state.level;
    redraw(widget);
}

static void battery_status_update_cb(struct battery_status_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_battery_status(widget, state); }
}

static struct battery_status_state battery_status_get_state(const zmk_event_t *eh) {
    return (struct battery_status_state){
        .level = zmk_battery_state_of_charge(),
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
        .usb_present = zmk_usb_is_powered(),
#endif
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_battery_status, struct battery_status_state,
                            battery_status_update_cb, battery_status_get_state)

ZMK_SUBSCRIPTION(widget_battery_status, zmk_battery_state_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_battery_status, zmk_usb_conn_state_changed);
#endif

static struct peripheral_status_state get_state(const zmk_event_t *_eh) {
    return (struct peripheral_status_state){.connected = zmk_split_bt_peripheral_is_connected()};
}

static void set_connection_status(struct zmk_widget_status *widget,
                                  struct peripheral_status_state state) {
    widget->state.connected = state.connected;
    redraw(widget);
}

static void output_status_update_cb(struct peripheral_status_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_connection_status(widget, state); }
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_peripheral_status, struct peripheral_status_state,
                            output_status_update_cb, get_state)
ZMK_SUBSCRIPTION(widget_peripheral_status, zmk_split_peripheral_status_changed);

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 160, 68);
    lv_obj_set_style_bg_opa(widget->obj, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(widget->obj, 0, 0);
    lv_obj_set_style_pad_all(widget->obj, 0, 0);

    /* Hammerbeam art: 140x68 frames cycling through one full pass. */
    lv_obj_t *art = lv_animimg_create(widget->obj);
    lv_animimg_set_src(art, (const void **)anim_imgs, ART_COUNT);
    lv_animimg_set_duration(art, CONFIG_CUSTOM_ANIMATION_SPEED);
    lv_animimg_set_repeat_count(art, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(art);
    lv_obj_set_pos(art, 0, 0);

    /* Status block over the art's top-left corner. */
    lv_obj_t *box = lv_obj_create(widget->obj);
    lv_obj_set_size(box, 58, 13);
    lv_obj_set_pos(box, 1, 1);
    lv_obj_set_style_bg_color(box, NV_BG, 0);
    lv_obj_set_style_bg_opa(box, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(box, 0, 0);
    lv_obj_set_style_radius(box, 0, 0);
    lv_obj_set_style_pad_all(box, 0, 0);

    lv_obj_t *outline = lv_obj_create(box);
    lv_obj_set_size(outline, 18, 9);
    lv_obj_set_pos(outline, 1, 2);
    lv_obj_set_style_bg_opa(outline, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(outline, 1, 0);
    lv_obj_set_style_border_color(outline, NV_FG, 0);
    lv_obj_set_style_radius(outline, 0, 0);
    lv_obj_set_style_pad_all(outline, 0, 0);

    widget->fill = lv_obj_create(outline);
    lv_obj_set_size(widget->fill, 0, 5);
    lv_obj_set_pos(widget->fill, 1, 1);
    lv_obj_set_style_bg_color(widget->fill, NV_FG, 0);
    lv_obj_set_style_bg_opa(widget->fill, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(widget->fill, 0, 0);
    lv_obj_set_style_radius(widget->fill, 0, 0);
    lv_obj_set_style_pad_all(widget->fill, 0, 0);

    widget->pct = lv_label_create(box);
    lv_obj_set_style_text_font(widget->pct, &lv_font_unscii_8, 0);
    lv_obj_set_style_text_color(widget->pct, NV_FG, 0);
    lv_obj_set_pos(widget->pct, 22, 2);
    lv_label_set_text(widget->pct, "--%");

    widget->link = lv_label_create(box);
    lv_obj_set_style_text_font(widget->link, &lv_font_unscii_8, 0);
    lv_obj_set_style_text_color(widget->link, NV_FG, 0);
    lv_obj_set_pos(widget->link, 48, 2);
    lv_label_set_text(widget->link, "X");

    sys_slist_append(&widgets, &widget->node);
    widget_battery_status_init();
    widget_peripheral_status_init();

    redraw(widget);
    return 0;
}

lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget) { return widget->obj; }
