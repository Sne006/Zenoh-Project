#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "zenoh-pico.h"

#define KEY "demo/latency"
#define MSG_COUNT 100
#define INTERVAL_MS 40
#define LOCATOR "tcp/127.0.0.1:7447"

int main(void) {
    printf("=== Zenoh-Pico Mode Publisher ===\n");

    z_owned_config_t config;
    z_config_default(&config);
    zp_config_insert(z_loan_mut(config), Z_CONFIG_MODE_KEY, "client");
    zp_config_insert(z_loan_mut(config), Z_CONFIG_CONNECT_KEY, LOCATOR);

    z_owned_session_t session;
    if (z_open(&session, z_move(config), NULL) < 0) {
        printf("ERROR: Could not open pico session\n");
        return -1;
    }

    if (zp_start_read_task(z_loan_mut(session), NULL) < 0 ||
        zp_start_lease_task(z_loan_mut(session), NULL) < 0) {
        printf("ERROR: Could not start background tasks\n");
        return -1;
    }
    printf("Zenoh-pico connected to %s\n", LOCATOR);

    z_view_keyexpr_t keyexpr;
    z_view_keyexpr_from_str(&keyexpr, KEY);

    z_owned_publisher_t pub;
    if (z_declare_publisher(z_loan(session), &pub, z_loan(keyexpr), NULL) < 0) {
        printf("ERROR: Could not declare publisher\n");
        return -1;
    }
    printf("Publishing %d messages on [%s] every %d ms...\n", MSG_COUNT, KEY, INTERVAL_MS);

    for (int i = 0; i < MSG_COUNT; i++) {
        char buf[256];
        ULONGLONG ts = GetTickCount64();
        snprintf(buf, sizeof(buf), "{\"seq\":%d,\"ts\":%llu}", i, ts);

        z_owned_bytes_t payload;
        z_bytes_copy_from_str(&payload, buf);
        z_publisher_put(z_loan(pub), z_move(payload), NULL);

        printf("SEND seq=%d\n", i);
        Sleep(INTERVAL_MS);
    }

    z_drop(z_move(pub));
    zp_stop_read_task(z_loan_mut(session));
    zp_stop_lease_task(z_loan_mut(session));
    z_drop(z_move(session));
    printf("Done.\n");
    return 0;
}
