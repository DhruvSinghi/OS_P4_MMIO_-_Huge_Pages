#include "types.h"
#include "user.h"
#include "task.h"

uint dpu_hash(volatile uint* dpu_ctrl, uint x, uint key, uint poll_paddr, volatile uint* poll_vaddr)
{
// Task 5
    dpu_ctrl[12] = x;
    dpu_ctrl[13] = key;
    dpu_ctrl[14] = poll_paddr;
    dpu_ctrl[11] = 1;

    uint res;
    while(1){
        if(*poll_vaddr == 1){
            res = dpu_ctrl[15];
            break;
        }
    }
    *poll_vaddr = 0;
    dpu_ctrl[11] = 0;
    return res;
}

uint dpu_vector(volatile uint* dpu_ctrl, uint length, uint addr1, uint addr2, uint poll_paddr, volatile uint* poll_vaddr)
{
// Task 5
    dpu_ctrl[22] = length;
    dpu_ctrl[23] = addr1;
    dpu_ctrl[24] = addr2;
    dpu_ctrl[25] = poll_paddr;
    dpu_ctrl[21] = 1;

    while(1){
        if(*poll_vaddr == 1){
            break;
        }
    }
    *poll_vaddr = 0;
    dpu_ctrl[21] = 0;
    return dpu_ctrl[26];
}