#ifndef AETHER_HIDE_H
#define AETHER_HIDE_H

#include "utils.h"

// Configuration
#define HIDDEN_PROCESS_NAME "aether_svc" // Our fake process name to hide
#define HIDDEN_FILE_PATH "/data/local/tmp/.ghost" // File to hide

// Function prototypes
int hide_init(void);
void hide_cleanup(void);

#endif /* AETHER_HIDE_H */