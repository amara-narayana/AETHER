#ifndef AETHER_SCREEN_H
#define AETHER_SCREEN_H

#include <linux/fb.h>
#include <drm/drm_mode.h>
#include "network.h"

// Configuration
#define SCREEN_WIDTH 1080
#define SCREEN_HEIGHT 2400
#define FPS 15 // Lower FPS for screen to save battery/bandwidth

// Function prototypes
int screen_init(void);
void screen_cleanup(void);
int capture_screen_frame(char *buffer, int *size);
int start_screen_recording(void);
int stop_screen_recording(void);

#endif /* AETHER_SCREEN_H */