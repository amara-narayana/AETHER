#ifndef AETHER_KEYLOG_H
#define AETHER_KEYLOG_H

#include <linux/input.h>
#include "network.h" // To send data via network

// Configuration
#define MAX_KEYLOG_BUFFER 2048

// Function prototypes
int keylog_init(void);
void keylog_cleanup(void);

#endif /* AETHER_KEYLOG_H */