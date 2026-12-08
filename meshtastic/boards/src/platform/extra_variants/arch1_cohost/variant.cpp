#include "configuration.h"

#ifdef ARCH1_COHOST

// The default 32-byte UART RX buffer drops bytes of larger client API frames.
// Runs before the console starts, so no LOG_ calls here.
void earlyInitVariant()
{
    Serial1.end();
    Serial1.setFIFOSize(2048);
}

#endif
