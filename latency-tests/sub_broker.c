#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "zenoh.h"

#define KEY "demo/latency"

double total_latency = 0;
int count = 0;

void data_handler(z_loaned_sample_t *sample, void *arg) {
    ULONGLONG recv_ts = GetTickCount64();

    z_owned_string_t payload_str;
    z_bytes_to_string(z_sample_payload(sample), &payload_str);

    unsigned long long send_ts = 0;
    int seq = 0;
    sscanf(z_string_data(z_loan(payload_str)), "{\"seq\":%d,\"ts\":%llu}", &seq, &send_ts);
    z_drop(z_move(payload_str));

    double latency_ms = (double)(recv_ts - send_ts);

    total_latency += latency_ms;
    count++;

    printf("RECV seq=%d  latency=%.2f ms\n", seq, latency_ms);
}

int main(void) {
    printf("=== Broker Mode Subscriber ===\n");

    z_owned_config_t config;
    z_config_default(&config);

    zc_config_insert_json5(z_loan_mut(config), "connect/endpoints", "[\"tcp/127.0.0.1:7447\"]");
    zc_config_insert_json5(z_loan_mut(config), "mode", "\"client\"");

    z_owned_session_t session;
    if (z_open(&session, z_move(config), NULL) < 0) {
        printf("ERROR: Could not open session\n");
        return -1;
    }
    printf("Connected to broker. Waiting for messages on [%s]...\n", KEY);

    z_view_keyexpr_t keyexpr;
    z_view_keyexpr_from_str(&keyexpr, KEY);

    z_owned_closure_sample_t closure;
    z_closure(&closure, data_handler, NULL, NULL);

    z_owned_subscriber_t sub;
    if (z_declare_subscriber(z_loan(session), &sub, z_loan(keyexpr), z_move(closure), NULL) < 0) {
        printf("ERROR: Could not declare subscriber\n");
        return -1;
    }

    printf("Press ENTER to stop...\n");
    getchar();

    if (count > 0)
        printf("\n--- Average latency over %d messages: %.2f ms ---\n", count, total_latency / count);

    z_drop(z_move(sub));
    z_drop(z_move(session));
    return 0;
}