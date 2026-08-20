#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "zenoh.h"

#define KEY "demo/latency"
#define MSG_COUNT 100
#define INTERVAL_MS 40

int main(void) {
    printf("=== Multicast Mode Publisher ===\n");

    z_owned_config_t config;
    z_config_default(&config);

    zc_config_insert_json5(z_loan_mut(config), "mode", "\"peer\"");
    zc_config_insert_json5(z_loan_mut(config), "scouting/multicast/enabled", "true");
    zc_config_insert_json5(z_loan_mut(config), "scouting/multicast/interface", "\"192.168.1.5\"");
    zc_config_insert_json5(z_loan_mut(config), "listen/endpoints", "[\"udp/192.168.1.5:0\"]");

    z_owned_session_t session;
    if (z_open(&session, z_move(config), NULL) < 0) {
        printf("ERROR: Could not open session\n");
        return -1;
    }
    printf("Running in multicast mode (bound to 192.168.1.5)\n");

    z_view_keyexpr_t keyexpr;
    z_view_keyexpr_from_str(&keyexpr, KEY);

    z_publisher_options_t pub_opts;
    z_publisher_options_default(&pub_opts);
    pub_opts.congestion_control = Z_CONGESTION_CONTROL_DROP;
    pub_opts.priority = Z_PRIORITY_REAL_TIME;

    z_owned_publisher_t pub;
    if (z_declare_publisher(z_loan(session), &pub, z_loan(keyexpr), &pub_opts) < 0) {
        printf("ERROR: Could not declare publisher\n");
        return -1;
    }
    printf("Publishing %d messages on [%s] every %d ms...\n", MSG_COUNT, KEY, INTERVAL_MS);
    printf("Waiting 3 seconds for peer discovery...\n");
    Sleep(3000);

    for (int i = 0; i < MSG_COUNT; i++) {
        char buf[256];
        ULONGLONG ts = GetTickCount64();
        snprintf(buf, sizeof(buf), "{\"seq\":%d,\"ts\":%llu}", i, ts);

        z_owned_bytes_t payload;
        z_bytes_from_static_str(&payload, buf);
        z_publisher_put(z_loan(pub), z_move(payload), NULL);

        printf("SEND seq=%d\n", i);
        Sleep(INTERVAL_MS);
    }

    z_drop(z_move(pub));
    z_drop(z_move(session));
    printf("Done.\n");
    return 0;
}
