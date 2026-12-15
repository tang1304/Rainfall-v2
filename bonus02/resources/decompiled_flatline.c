void default_execute(uint *param_1)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[FLATLINE] Executing construct %u: %s\n",(ulong)*param_1,param_1 + 2);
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

void FUN_001010e0(void)
{
  __cxa_finalize();
  return;
}

void print_banner(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  printf("\x1b[0;35m");
  puts("  [FLATLINE] ROM construct system.");
  puts("  [FLATLINE] Construct manager v2.0");
  printf("\x1b[0m");
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void delete_construct(uint param_1)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if ((param_1 < construct_count) && (*(long *)(constructs + (ulong)param_1 * 8) != 0)) {
    printf("[FLATLINE] Deleting construct %u\n",(ulong)param_1);
    free(*(void **)(constructs + (ulong)param_1 * 8));
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void update_construct(uint param_1)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if ((param_1 < construct_count) && (*(long *)(constructs + (ulong)param_1 * 8) != 0)) {
    printf("[FLATLINE] Update data for construct %u: ",(ulong)param_1);
    fflush(stdout);
    read(0,(void *)(*(long *)(constructs + (ulong)param_1 * 8) + 0x28),0xa0);
    printf("[FLATLINE] Construct %u updated.\n",(ulong)param_1);
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void run_construct(uint param_1)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if ((param_1 < construct_count) && (*(long *)(constructs + (ulong)param_1 * 8) != 0)) {
    (**(code **)(*(long *)(constructs + (ulong)param_1 * 8) + 0x68))
              (*(long *)(constructs + (ulong)param_1 * 8) + 0x28);
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

uint * new_construct(char *param_1)
{
  long lVar1;
  uint *puVar2;
  ulong uVar3;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if (construct_count < 4) {
    puVar2 = (uint *)malloc(0x70);
    if (puVar2 == (uint *)0x0) {
      puVar2 = (uint *)0x0;
    }
    else {
      *puVar2 = construct_count;
      puVar2[1] = 1;
      *(code **)(puVar2 + 0x1a) = default_execute;
      strncpy((char *)(puVar2 + 2),param_1,0x1f);
      memset(puVar2 + 10,0,0x40);
      uVar3 = (ulong)construct_count;
      construct_count = construct_count + 1;
      *(uint **)(constructs + uVar3 * 8) = puVar2;
      printf("[FLATLINE] Construct %u created: %s\n",(ulong)*puVar2,puVar2 + 2);
    }
  }
  else {
    puVar2 = (uint *)0x0;
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return puVar2;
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
  new_construct("DIXIE");
  new_construct("WINTERMUTE");
  delete_construct(0);
  update_construct(0);
  run_construct(0);
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}