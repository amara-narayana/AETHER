#ifndef AETHER_SCREENSHOT_H
#define AETHER_SCREENSHOT_H

#include <linux/fb.h>
#include "network.h"

// Configuration
#define MAX_SCREENSHOT_SIZE (1920 * 1080 * 4) // Max 1080p RGBA

// Function prototypes
int screenshot_init(void);
void screenshot_cleanup(void);
int take_screenshot(char *buffer, int *size);

#endif /* AETHER_SCREENSHOT_H */