cmake_minimum_required(VERSION 3.16)
project(zenoh_latency_tests C)

set(CMAKE_C_STANDARD 11)

# ── zenoh-c ──────────────────────────────────────────────────────────────────
find_package(zenohc REQUIRED)

# ── Broker mode ──────────────────────────────────────────────────────────────
add_executable(pub_broker pub_broker.c)
target_link_libraries(pub_broker zenohc::lib)

add_executable(sub_broker sub_broker.c)
target_link_libraries(sub_broker zenohc::lib)

# ── Peer to peer mode ─────────────────────────────────────────────────────────
add_executable(pub_peer pub_peer.c)
target_link_libraries(pub_peer zenohc::lib)

add_executable(sub_peer sub_peer.c)
target_link_libraries(sub_peer zenohc::lib)

# ── Multicast mode ───────────────────────────────────────────────────────────
add_executable(pub_multicast pub_multicast.c)
target_link_libraries(pub_multicast zenohc::lib)

add_executable(sub_multicast sub_multicast.c)
target_link_libraries(sub_multicast zenohc::lib)

# ── Zenoh-pico mode ──────────────────────────────────────────────────────────
find_package(zenohpico REQUIRED)

add_executable(pub_pico pub_pico.c)
target_link_libraries(pub_pico zenohpico::lib)

add_executable(sub_pico sub_pico.c)
target_link_libraries(sub_pico zenohpico::lib)
