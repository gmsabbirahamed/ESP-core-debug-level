#include <Arduino.h>
#include "log.h"

static const char* TAG = "MAIN";

void setup() {
    Serial.begin(115200);
    delay(300);

#if CORE_DEBUG_LEVEL >= 3
    LOGI(TAG, "Firmware version  : %s", "1.2.3");
    LOGI(TAG, "Build time        : %s %s", __DATE__, __TIME__);
    LOGI(TAG, "CORE_DEBUG_LEVEL  : %d", CORE_DEBUG_LEVEL);
#endif

    LOGE(TAG, "System starting...");

#if CORE_DEBUG_LEVEL >= 4
    LOGD(TAG, "Free heap at boot = %lu bytes", ESP.getFreeHeap());
#endif
}

void loop() {
    static uint32_t counter = 0;
    counter++;

#if CORE_DEBUG_LEVEL >= 5
    LOGV(TAG, "Loop counter = %lu", counter);
#endif

    if (counter % 100 == 0) {
        LOGI(TAG, "Alive (%lu)", counter);
    }

    if (counter == 500) {
        LOGE(TAG, "Simulated critical fault!");
    }

    delay(200);
}
