#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
typedef struct {int unused;} lv_timer_t;
typedef struct {int unused;} lv_display_t;
typedef struct {int lvgl_port_cfg;unsigned buffer_size;bool double_buffer;struct {bool buff_dma,buff_spiram,sw_rotate;} flags;} bsp_display_cfg_t;
#define ESP_LVGL_PORT_INIT_CONFIG() 7
#define BSP_LCD_DRAW_BUFF_SIZE 36000
#define pdMS_TO_TICKS(x) (x)
static int64_t test_now;
static int test_timer_ms,test_delay,test_brightness,test_ui_calls,test_off_calls;
static bsp_display_cfg_t test_cfg;
static inline int64_t esp_timer_get_time(void){return test_now;}
static inline void ui_init(void){test_ui_calls++;}
static inline lv_display_t *bsp_display_start_with_config(const bsp_display_cfg_t *c){test_cfg=*c;return NULL;}
static inline void lv_timer_create(void (*cb)(lv_timer_t *),unsigned ms,void *arg){(void)cb;(void)arg;test_timer_ms=(int)ms;}
static inline void bsp_display_backlight_off(void){test_off_calls++;}
static inline void vTaskDelay(int ms){test_delay=ms;}
static inline void bsp_display_brightness_set(int n){test_brightness=n;}
static int test_rpm,test_gear;
static inline void ui_tach_set_rpm(int n){test_rpm=n;}
static inline void ui_tach_set_gear(int n){test_gear=n;}
/* Dependencies used solely by the OLD callback's hidden legacy label updates. */
#define SENSOR_SOURCE_CAN 1
#define SENSOR_SOURCE 1
#define GPS_MIN_VALID_MPH 3.0f
static float rpmNow,g_speed_mph;
static struct {float afr,boost_psi,fuel_comp;} g_gauge_data;
static int ui_label_odometer_value,ui_label_mph_value,green_color;
static inline double odometer_get_miles(void){return 0;}
static inline void update_label_if_needed(int l,char *v,int c){(void)l;(void)v;(void)c;}
static inline void lv_label_set_text(int l,const char *v){(void)l;(void)v;}
static inline void tach_set_rpm(int rpm){ui_tach_set_rpm(rpm);}
