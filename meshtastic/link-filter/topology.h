// Edit this file: node IDs and who may hear whom.
// Links follow MSc-THESIS/figures/field test diagram. Weak links count as
// connected.
#pragma once
#include <stdint.h>

enum Node : uint8_t { GW1, GW2, S1, S2, S3, S4, S5, R1, R2, R3, R4, NODE_COUNT };

// Last byte of each node number (node !a1b2c3d4 -> 0xd4). GW = co-host.
// 0x00 means not filled in: a filtered build will not compile.
constexpr uint8_t NODE_ID[NODE_COUNT] = {
    0x00, // GW1
    0x00, // GW2
    0x00, // S1
    0x00, // S2
    0x00, // S3
    0x00, // S4
    0x00, // S5
    0x00, // R1
    0x00, // R2
    0x00, // R3
    0x00, // R4
};

struct Link {
    Node a, b; // both directions
};

#if defined(LINK_ARCH_B)
constexpr Link LINKS[] = {
    {GW1, GW2}, {GW1, R2}, {GW1, R4}, {GW2, R4}, {GW2, R1}, {GW2, R3 /* weak */}, {R1, R3},
    {GW1, S1},  {GW1, S3}, {GW1, S4 /* weak */}, {GW1, S5}, {GW2, S2}, {GW2, S3}, {GW2, S5},
    {R2, S1},   {R1, S2},  {R4, S3},  {R4, S5},  {S1, S4},
};
#elif defined(LINK_ARCH_C)
// Sensors use LoRaWAN in C, so they are not on the mesh
constexpr Link LINKS[] = {
    {GW1, GW2}, {GW1, R2}, {GW1, R4}, {GW2, R4}, {GW2, R1}, {GW2, R3 /* weak */}, {R1, R3},
};
#else
#error "Define LINK_ARCH_B or LINK_ARCH_C"
#endif
