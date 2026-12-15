void FUN_00401130(char *param_1,char **param_2,int param_3)
{
  strtoul(param_1,param_2,param_3);
  return;
}

void process_input(void)
{
  int iVar1;
  undefined4 uVar2;
  long in_FS_OFFSET;
  uint local_a0;
  char local_98 [5];
  undefined1 auStack_93 [131];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[NEUROMANCER] Interface: ");
  fflush(stdout);
  gets(local_98);
  iVar1 = strncmp(local_98,"NODE:",5);
  if (iVar1 == 0) {
    uVar2 = FUN_00401130(auStack_93,0,10);
    show_node(uVar2);
  }
  else {
    iVar1 = strncmp(local_98,"LIST",4);
    if (iVar1 == 0) {
      for (local_a0 = 0; local_a0 < node_count; local_a0 = local_a0 + 1) {
        show_node(local_a0);
      }
    }
    else {
      puts("[NEUROMANCER] Unknown command.");
    }
  }
  if (local_10 == *(long *)(in_FS_OFFSET + 0x28)) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}

void console_handshake(void)
{
  char *pcVar1;
  long in_FS_OFFSET;
  char local_58 [72];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[NEUROMANCER] Console handle: ");
  fflush(stdout);
  pcVar1 = fgets(local_58,0x40,stdin);
  if (pcVar1 != (char *)0x0) {
    printf("[NEUROMANCER] Trace echo: ");
    printf(local_58);
  }
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void info_leak(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[NEUROMANCER] puts@libc: %p\n",puts);
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void handle_command(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  info_leak();
  console_handshake();
  process_input();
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
  printf("\x1b[0;35m");
  puts("  [NEUROMANCER] I am the land of the dead.");
  puts("  [NEUROMANCER] You should not be here.");
  printf("\x1b[0m");
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void default_handler(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  puts("[NEUROMANCER] Default handler invoked.");
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void init_nodes(void)
{
  long lVar1;
  long in_FS_OFFSET;
  uint local_14;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  for (local_14 = 0; local_14 < 0xc; local_14 = local_14 + 1) {
    *(uint *)(nodes + (ulong)local_14 * 0x28) = local_14;
    *(uint *)(nodes + (ulong)local_14 * 0x28 + 4) = local_14 % 3;
    *(undefined4 *)(nodes + (ulong)local_14 * 0x28 + 8) = 0;
    snprintf(nodes + (ulong)local_14 * 0x28 + 0xc,0x10,"NODE_%04x",(ulong)(local_14 * 0x1a2b));
    *(code **)(nodes + (ulong)local_14 * 0x28 + 0x20) = default_handler;
  }
  node_count = 0xc;
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

undefined8 main(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  init_nodes();
  print_banner();
  handle_command();
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}