#include "types.h"
#include "user.h"
#include "dma.h"

void ssd_dma_read(volatile uint* ssd_ctrl, ssd_dma_desc desc)
{
// Task 4
ssd_ctrl[12] = desc.src;
ssd_ctrl[13] = desc.dst;
ssd_ctrl[14] = desc.length;
ssd_ctrl[15] = desc.poll_paddr;
ssd_ctrl[11] = 1;

while (1)
{
    if(*desc.poll_vaddr == 1)
        break;
}
*desc.poll_vaddr = 0;
ssd_ctrl[11] = 0;
}

void ssd_dma_write(volatile uint* ssd_ctrl, ssd_dma_desc desc)
{
// Task 4
ssd_ctrl[22] = desc.src;
ssd_ctrl[23] = desc.dst;
ssd_ctrl[24] = desc.length;
ssd_ctrl[25] = desc.poll_paddr;
ssd_ctrl[21] = 1;

while (1)
{
    if(*desc.poll_vaddr == 1)
        break;
}
*desc.poll_vaddr = 0;
ssd_ctrl[21] = 0;
}