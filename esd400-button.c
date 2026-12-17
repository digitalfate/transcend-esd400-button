// esd400-button.c — Monitor the One Touch Backup button on Transcend ESD400 SSD
//
// Build: gcc -O2 -Wall -o esd400-button esd400-button.c -lusb-1.0
// Usage: sudo ./esd400-button /path/to/script.sh


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/wait.h>
#include <libusb-1.0/libusb.h>

#define VENDOR_ID       0x174c
#define PRODUCT_ID      0x07d1

#define BM_REQUEST_TYPE 0x80
#define B_REQUEST       0x06
#define W_VALUE         0x03FF
#define W_INDEX         0x0001
#define W_LENGTH        16

#define POLL_INTERVAL_MS 150
#define DEBOUNCE_COUNT   2

static volatile sig_atomic_t g_stop = 0;

static void sig_handler(int sig) {
    (void) sig;
    
	g_stop = 1;
}

static void log_msg(const char *msg) {
    time_t now = time(NULL);
    char ts[32];

    strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(stderr, "[%s] %s\n", ts, msg);
}

// Run user script in background (double-fork, no zombies)
static void run_script(const char *script) {

    if (!script || !script[0]) return;

    pid_t pid = fork();

    if (pid < 0) return;
    if (pid == 0) {
        setsid();
        pid_t pid2 = fork();
        if (pid2 < 0) _exit(1);
        if (pid2 == 0) {
            execl(script, script, (char *)NULL);
            _exit(127);
        }
        _exit(0);
    }
    waitpid(pid, NULL, 0);
}

int main(int argc, char **argv) {
    const char *script = (argc >= 2 && argv[1][0])
        ? argv[1]
        : "/etc/esd400-button/on-press.sh";

    signal(SIGINT,  sig_handler);
    signal(SIGTERM, sig_handler);

    if (libusb_init(NULL) < 0) {
        log_msg("libusb_init failed");
        return 1;
    }

    libusb_device_handle *handle = NULL;
    int last_state = -1;   // -1 unknown, 0 released, 1 pressed
    int same_count = 0;
    int stable = -1;

    log_msg("ESD400 button poller started");
    fprintf(stderr, "  script: %s\n", script);

    while (!g_stop) {
        if (!handle) {
            handle = libusb_open_device_with_vid_pid(NULL, VENDOR_ID, PRODUCT_ID);
            if (!handle) {
                sleep(1);
                continue;
            }
            log_msg("Device opened");
            last_state = -1;
            same_count = 0;
            stable = -1;
        }

        unsigned char data[W_LENGTH];
        int r = libusb_control_transfer(handle,
                                         BM_REQUEST_TYPE, B_REQUEST,
                                         W_VALUE, W_INDEX,
                                         data, W_LENGTH, 1000);
        if (r < 0) {
            if (r == LIBUSB_ERROR_NO_DEVICE || r == LIBUSB_ERROR_IO) {
                log_msg("Device disconnected");
                libusb_close(handle);
                handle = NULL;
            }
            usleep(POLL_INTERVAL_MS * 1000);
            continue;
        }

        int state;
        if      (data[0] == 0xAA && data[1] == 0xAA) state = 1;
        else if (data[0] == 0x55 && data[1] == 0x55) state = 0;
        else                                         state = -1;

        if (state == -1) {
            same_count = 0;
            last_state = -1;
        } else if (state == last_state) {
            same_count++;
        } else {
            last_state = state;
            same_count = 1;
        }

        if (same_count >= DEBOUNCE_COUNT && state != stable) {
            stable = state;
            if (stable == 1) {
                log_msg("BUTTON PRESSED");
                run_script(script);
            } else {
                log_msg("BUTTON RELEASED");
            }
        }

        usleep(POLL_INTERVAL_MS * 1000);
    }

    if (handle) libusb_close(handle);
    libusb_exit(NULL);
    log_msg("ESD400 button poller stopped");

    return 0;
}
