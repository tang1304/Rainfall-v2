void alloc_block(uint param_1,char *param_2)
{
  long lVar1;
  uint *__ptr;
  void *__buf;
  ulong uVar2;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if (block_count < 8) {
    __ptr = (uint *)malloc(0x20);
    __buf = malloc((ulong)param_1);
    if ((__ptr == (uint *)0x0) || (__buf == (void *)0x0)) {
      free(__ptr);
      free(__buf);
    }
    else {
      *__ptr = block_count;
      __ptr[1] = param_1;
      *(code **)(__ptr + 6) = default_on_free;
      strncpy((char *)(__ptr + 2),param_2,0xf);
      uVar2 = (ulong)block_count;
      block_count = block_count + 1;
      *(uint **)(blocks + uVar2 * 8) = __ptr;
      printf("[ZION] Block %u allocated (%u bytes) label=%s\n",(ulong)*__ptr,(ulong)param_1,
             __ptr + 2);
      printf("[ZION] Data: ");
      fflush(stdout);
      read(0,__buf,(ulong)(param_1 + 0x40));
      free(__buf);
    }
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void default_on_free(void)
{
  long in_FS_OFFSET;
  
  if (*(long *)(in_FS_OFFSET + 0x28) != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void free_block(uint param_1)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if ((param_1 < block_count) && (*(long *)(blocks + (ulong)param_1 * 8) != 0)) {
    printf("[ZION] Freeing block %u\n",(ulong)param_1);
    (**(code **)(*(long *)(blocks + (ulong)param_1 * 8) + 0x18))
              (*(undefined8 *)(blocks + (ulong)param_1 * 8));
    free(*(void **)(blocks + (ulong)param_1 * 8));
    *(undefined8 *)(blocks + (ulong)param_1 * 8) = 0;
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void FUN_00101020(void)
{
  (*(code *)(undefined *)0x0)();
  return;
}

void FUN_001010d0(void)
{
  __cxa_finalize();
  return;
}

void list_blocks(void)
{
  long lVar1;
  long in_FS_OFFSET;
  uint local_14;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  for (local_14 = 0; local_14 < block_count; local_14 = local_14 + 1) {
    if (*(long *)(blocks + (ulong)local_14 * 8) != 0) {
      printf("[ZION] Block %u: label=%s size=%u\n",(ulong)**(uint **)(blocks + (ulong)local_14 * 8),
             *(long *)(blocks + (ulong)local_14 * 8) + 8,
             (ulong)*(uint *)(*(long *)(blocks + (ulong)local_14 * 8) + 4));
    }
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void print_banner(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  printf("\x1b[0;32m");
  puts("  [ZION] The station endures.");
  puts("  [ZION] Memory allocator v1.1");
  printf("\x1b[0m");
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

undefined8 main(void)
{
  long lVar1;
  __uid_t __euid;
  __uid_t __ruid;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  __euid = geteuid();
  __ruid = geteuid();
  setreuid(__ruid,__euid);
  print_banner();
  alloc_block(0x40,"ALPHA");
  alloc_block(0x40,&DAT_001020d9);
  list_blocks();
  free_block(0);
  free_block(1);
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}
