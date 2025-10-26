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
  int paddr;
  int size;

  if(argint(0, &paddr) == -1)
    return -1;
  if(argint(1, &size) == -1)
    return -1;
  
  //cprintf("Reached system call!\n");
  //cprintf("Current process size:%d, %d, %x", paddr, size, myproc()->sz);
  
  //TODO: IO_sizealign_Error (size % pgsize)
  if(size & (PGSIZE-1))
  {
    cprintf(IO_sizealign_Error);
    return -1;
  }

  //TODO: physical address offset bits are 0
  if(paddr & (PGSIZE-1))
  {
    cprintf(IO_addralign_Error);
    return -1;
  }

  //TODO: Handle errors for physical address space, use memlayout.h #defines, IO_addrspace_Error
  if(
    (paddr < DPU_Base1 || paddr + size > DPU_Base1 + DPU_Size1) &&
    (paddr < DPU_Base2 || paddr + size > DPU_Base2 + DPU_Size2) &&
    (paddr < SSD_Base || paddr  + size > SSD_Base + SSD_Size)
  )
  {
    cprintf(IO_addrspace_Error);
    return -1;
  }

  //TODO: DOUBT: Use mappages to allocate and map the virtual address, but what va to use?
  //looping (can cause panic error) or counter (add somewhere??)
  // Based on current process -> size --> find starting VA

  //
  int base_va = PGROUNDUP(myproc()->sz);
  int num_pages = size / PGSIZE;

  if(base_va + size - 1 > 0xFFFFFFFF)
  {
    cprintf(IO_userspace_Error);
    return -1;
  }

  int va = base_va;
  int perm = PTE_P | PTE_W | PTE_PCD | PTE_PWT | PTE_DEV | PTE_U;
  for(int i = 1; i <= num_pages; i++)
  {
    mappages(myproc()->pgdir, (char*)va, PGSIZE, paddr, perm);
    va += PGSIZE;
    paddr += PGSIZE;
  }
  myproc()->sz = base_va + num_pages*PGSIZE;
  lcr3(V2P(myproc()->pgdir));

  return base_va;
}

int
sys_hpmap(void)
{
// Task 3
  int paddr;
  int size;

  if(argint(0, &paddr) == -1)
    return -1;
  if(argint(1, &size) == -1)
    return -1;

  if(size & (HPSIZE-1))
  {
    cprintf(HP_sizealign_Error);
    return -1;
  }

  if(paddr & (HPSIZE-1))
  {
    cprintf(HP_addralign_Error);
    return -1;
  }

  if(paddr < HUGE_PAGE_START || paddr + size - 1 > HUGE_PAGE_END)
  {
    cprintf(HP_addrspace_Error);
    return -1;
  }

  int base_va = HPROUNDUP(myproc()->sz);
  int num_pages = size / HPSIZE;

  if(base_va + size - 1 > 0xFFFFFFFF)
  {
    cprintf(HP_userspace_Error);
    return -1;
  }

  int va = base_va;
  int perm = PTE_P | PTE_W | PTE_PCD | PTE_PWT | PTE_U;
  for(int i = 1; i <= num_pages; i++)
  {
    hpmappages(myproc()->pgdir, (char*)va, HPSIZE, paddr, perm);
    va += HPSIZE;
    paddr += HPSIZE;
    
  }
  myproc()->sz = base_va + num_pages*HPSIZE;
  lcr3(V2P(myproc()->pgdir));

  return base_va;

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

