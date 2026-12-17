#ifndef AETHER_CAMERA_H
#define AETHER_CAMERA_H

#include <linux/videodev2.h>
#include "network.h"

// Configuration
#define CAMERA_WIDTH 1920
#define CAMERA_HEIGHT 1080
#define FPS 30
#define FORMAT_V4L2_PIX_FMT_MJPEG V4L2_PIX_FMT_MJPEG // Compressed to save bandwidth

// Function prototypes
int camera_init(void);
void camera_cleanup(void);
int capture_frame(char *buffer, int *size);
int start_video_stream(int quality);
int stop_video_stream(void);

#endif /* AETHER_CAMERA_H */