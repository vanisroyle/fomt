#include "prelude.h"

struct DmaTransfer
{
    void const * source;
    void * destination;
    u32 control;
};

EC SECTION(".text.g5_080D0EBC") void Dma_ExecuteTransfer(void const * source, void * destination, u32 control, void volatile * dma)
{
    // Program the DMA control block with one incrementing multi-store.
    asm volatile("stm r3!, {r0, r1, r2}");
}
