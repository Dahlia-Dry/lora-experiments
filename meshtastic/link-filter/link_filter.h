// Software link filter for field tests: drop packets whose last transmitter is
// not a neighbour of this node in topology.h.
#pragma once
#include <stddef.h>
#include "topology.h"

// IDs must be filled in and different from each other
constexpr bool idUnique(int i, int j)
{
    return j >= NODE_COUNT ? true : (NODE_ID[i] != NODE_ID[j] && idUnique(i, j + 1));
}
constexpr bool idsValid(int i)
{
    return i >= NODE_COUNT ? true : (NODE_ID[i] != 0 && idUnique(i, i + 1) && idsValid(i + 1));
}
static_assert(idsValid(0), "topology.h: fill in NODE_ID with unique, non-zero last bytes");

inline int nodeIndex(uint8_t id)
{
    for (int i = 0; i < NODE_COUNT; i++)
        if (NODE_ID[i] == id)
            return i;
    return -1;
}

// relayByte: the packet header's relay_node (last byte of whoever transmitted it)
inline bool linkAllowed(uint32_t myNodeNum, uint8_t relayByte)
{
    // same rule as NodeDB::getLastByteOfNodeNum
    int me = nodeIndex((myNodeNum & 0xFF) ? (myNodeNum & 0xFF) : 0xFF);
    if (me < 0)
        return true; // nodes not in the table (e.g. a monitor) hear everything
    int tx = nodeIndex(relayByte);
    if (tx < 0)
        return false;
    for (const Link &l : LINKS)
        if ((l.a == me && l.b == tx) || (l.b == me && l.a == tx))
            return true;
    return false;
}
