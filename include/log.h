#pragma once
#include <Arduino.h>
#include <esp_log.h>

/*
CORE_DEBUG_LEVEL meaning (Arduino ESP32):
0 = NONE
1 = ERROR
2 = WARN
3 = INFO
4 = DEBUG
5 = VERBOSE
*/

/* =========================================================
   Compile-time hardening based on CORE_DEBUG_LEVEL
   ========================================================= */

#if CORE_DEBUG_LEVEL == 0

    /* ---------- NO LOGGING AT ALL ---------- */
    #define LOGE(tag, fmt, ...) ((void)0)
    #define LOGW(tag, fmt, ...) ((void)0)
    #define LOGI(tag, fmt, ...) ((void)0)
    #define LOGD(tag, fmt, ...) ((void)0)
    #define LOGV(tag, fmt, ...) ((void)0)

    static inline void log_set_global(esp_log_level_t) {}
    static inline void log_set_tag(const char*, esp_log_level_t) {}

#elif CORE_DEBUG_LEVEL == 1

    /* ---------- ERROR ONLY ---------- */
    #define LOGE(tag, fmt, ...) ESP_LOGE(tag, fmt, ##__VA_ARGS__)
    #define LOGW(tag, fmt, ...) ((void)0)
    #define LOGI(tag, fmt, ...) ((void)0)
    #define LOGD(tag, fmt, ...) ((void)0)
    #define LOGV(tag, fmt, ...) ((void)0)

    static inline void log_set_global(esp_log_level_t) {}
    static inline void log_set_tag(const char*, esp_log_level_t) {}

#else

    /* ---------- FULL LOGGING ---------- */
    #define LOGE(tag, fmt, ...) ESP_LOGE(tag, fmt, ##__VA_ARGS__)
    #define LOGW(tag, fmt, ...) ESP_LOGW(tag, fmt, ##__VA_ARGS__)
    #define LOGI(tag, fmt, ...) ESP_LOGI(tag, fmt, ##__VA_ARGS__)
    #define LOGD(tag, fmt, ...) ESP_LOGD(tag, fmt, ##__VA_ARGS__)
    #define LOGV(tag, fmt, ...) ESP_LOGV(tag, fmt, ##__VA_ARGS__)

    static inline void log_set_global(esp_log_level_t level) {
        esp_log_level_set("*", level);
    }

    static inline void log_set_tag(const char* tag, esp_log_level_t level) {
        esp_log_level_set(tag, level);
    }

#endif
