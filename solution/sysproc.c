#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

#define IO_addralign_Error 	"XV6_TEST: IO Mapping Physical Address is not aligned to 4KB!\n"
#define IO_sizealign_Error	"XV6_TEST: IO Mapping size is not aligned to 4KB!\n"
#define IO_addrspace_Error	"XV6_TEST: IO Mapping Physical Address is not within device space!\n"
#define IO_userspace_Error	"XV6_TEST: IO Mapping Virtual Address exceeds user space!\n"
#define HP_addralign_Error 	"XV6_TEST: HP Mapping Physical Address is not aligned to 4MB!\n"
#define HP_sizealign_Error	"XV6_TEST: HP Mapping size is not aligned to 4MB!\n"
#define HP_addrspace_Error	"XV6_TEST: HP Mapping Physical Address is not within huge page space!\n"
#define HP_userspace_Error	"XV6_TEST: HP Mapping Virtual Address exceeds user space!\n"

int
sys_iomap(void)
{
// Task 1
  return 0;
}

int
sys_hpmap(void)
{
// Task 3
  return 0;
}

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

extern void DPU_loop(void);

int
sys_dpu(void)
{
  DPU_loop();
  return 0;
}

extern void SSD_loop(void);

int
sys_ssd(void)
{
  SSD_loop();
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

