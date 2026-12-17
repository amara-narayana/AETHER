#include "screenshot.h"
#include <linux/fb.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

static struct fb_info *fb_info;
static struct mutex screenshot_mutex;

/**
 * Initializes the screenshot module by finding the primary framebuffer.
 */
int screenshot_init(void) {
    // Find the first available framebuffer device
    // In a real implementation, we'd iterate through registered fb_info structures
    printk(KERN_INFO "[AETHER] Initializing Screenshot Module...\n");
    
    // Placeholder: Assume we found the primary display
    // In reality, we'd use find_first_fb() or similar kernel helper
    fb_info = NULL; 
    mutex_init(&screenshot_mutex);
    
    DPRINTK("Screenshot module initialized.\n");
    return 0;
}

/**
 * Captures the current screen content into the provided buffer.
 * @param buffer Output buffer for raw pixel data (RGBA)
 * @param size Pointer to store the size of the captured image
 * @return 0 on success, negative error code on failure
 */
int take_screenshot(char *buffer, int *size) {
    if (!fb_info || !buffer || !size) {
        return -EINVAL;
    }

    mutex_lock(&screenshot_mutex);

    // Calculate size based on resolution and bits per pixel
    int width = fb_info->var.xres;
    int height = fb_info->var.yres;
    int bpp = fb_info->var.bits_per_pixel / 8;
    int line_length = fb_info->fix.line_length;
    
    // Ensure buffer is large enough
    if (*size < width * height * bpp) {
        mutex_unlock(&screenshot_mutex);
        return -ENOMEM;
    }

    // Copy data from framebuffer memory to user/kernel buffer
    // Note: fb_info->screen_ptr points to the actual video memory
    memcpy(buffer, fb_info->screen_ptr, width * height * bpp);
    
    *size = width * height * bpp;
    
    mutex_unlock(&screenshot_mutex);
    
    DPRINTK("Screenshot taken: %dx%d, size=%d bytes\n", width, height, *size);
    
    return 0;
}

/**
 * Cleans up the screenshot module.
 */
void screenshot_cleanup(void) {
    fb_info = NULL;
    mutex_destroy(&screenshot_mutex);
    DPRINTK("Screenshot module cleaned up.\n");
}