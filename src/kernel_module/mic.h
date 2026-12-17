#ifndef AETHER_MIC_H
#define AETHER_MIC_H

#include <linux/pcm.h>
#include "network.h"

// Configuration
#define MIC_BUFFER_SIZE 4096 // Bytes per chunk
#define SAMPLE_RATE 44100    // Hz
#define CHANNELS 2           // Stereo
#define BIT_DEPTH 16         // Bits per sample

// Function prototypes
int mic_init(void);
void mic_cleanup(void);
int start_mic_capture(char *buffer, int *size);
int stop_mic_capture(void);

#endif /* AATHER_MIC_H */