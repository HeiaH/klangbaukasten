/* SPDX-License-Identifier: MPL-2.0 */
/* KlangBaukasten OS — fm1-base platform contract */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "KLANGBAU"
#define APP_SPLASH_RGB RGB(151, 245, 191)
#define APP_BLOCK 256u
#define APP_TOUCH

enum { OBJ_SONG, OBJ_PANEL, OBJ_BLE, OBJ_NOBJ };
#define APP_STORE_MAP {0xF8000u, 0xDC000u, 0xDE000u}

void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a, const char *b);

#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
