#ifndef AETHER_UTILS_H
#define AETHER_UTILS_H

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netdevice.h>
#include <linux/inet.h>
#include <linux/skbuff.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/string.h>
#include <linux/jiffies.h>

// Configuration Constants
#define AETHER_VERSION "1.0.0-alpha"
#define BEACON_INTERVAL_SEC 300 // 5 minutes default
#define MAX_PAYLOAD_SIZE 1024

// Debug Macros
#ifdef DEBUG
    #define DPRINTK(fmt, ...) printk(KERN_DEBUG "[AETHER] " fmt, ##__VA_ARGS__)
#else
    #define DPRINTK(fmt, ...) do {} while (0)
#endif

// Helper to get current time as milliseconds
static inline unsigned long get_time_ms(void) {
    return jiffies_to_msecs(jiffies);
}

#endif /* AETHER_UTILS_H */