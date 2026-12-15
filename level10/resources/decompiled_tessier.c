
void authenticate(void)
{
  uint uVar1;
  int iVar2;
  long in_FS_OFFSET;
  char local_58 [72];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[T-A] Authentication token: ");
  FUN_00401180(stdout);
  gets(local_58);
  uVar1 = create_session(local_58);
  if ((int)uVar1 < 0) {
    puts("[T-A] Session limit reached.");
  }
  else {
    iVar2 = strncmp(local_58,"TA_ROOT_",8);
    if (iVar2 == 0) {
      *(undefined4 *)(sessions + (long)(int)uVar1 * 0x2c + 4) = 0xff;
      printf("[T-A] Root access granted. Session %d.\n",(ulong)uVar1);
      printf("[T-A] Vault: %s\n",0x40417c);
    }
    else {
      printf("[T-A] Access denied. Session %d terminated.\n",(ulong)uVar1);
      *(undefined4 *)(sessions + (long)(int)uVar1 * 0x2c + 8) = 0;
    }
  }
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

uint create_session(char *param_1)
{
  long lVar1;
  uint uVar2;
  uint uVar3;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if (session_count < 4) {
    *(uint *)(sessions + (ulong)session_count * 0x2c) = session_count;
    *(undefined4 *)(sessions + (ulong)session_count * 0x2c + 4) = 0;
    *(undefined4 *)(sessions + (ulong)session_count * 0x2c + 8) = 1;
    strncpy(sessions + (ulong)session_count * 0x2c + 0xc,param_1,0x1f);
    uVar2 = session_count + 1;
    uVar3 = session_count;
  }
  else {
    uVar2 = session_count;
    uVar3 = 0xffffffff;
  }
  session_count = uVar2;
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}

void format_log(void)
{
  size_t sVar1;
  long in_FS_OFFSET;
  char local_38 [40];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[T-A] Session tag: ");
  FUN_00401180(stdout);
  fgets(local_38,0x20,stdin);
  sVar1 = strcspn(local_38,"\n");
  local_38[sVar1] = '\0';
  printf("[T-A] Tag accepted: ");
  printf(local_38);
  putchar(10);
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void FUN_00401180(FILE *param_1)
{
  fflush(param_1);
  return;
}

void FUN_00401020(void)
{
  (*(code *)(undefined *)0x0)();
  return;
}

void init_sessions(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  memset(sessions,0,0xb0);
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void init_vault(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  vault._0_4_ = 0xcafebabe;
  vault._4_4_ = 0x200;
  vault._8_4_ = 3;
  strncpy(vault + 0xc,"T-A_VAULT",0xf);
  memset(vault + 0x1c,0,0x100);
  strncpy(vault + 0x1c,&DAT_00402018,0xff);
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
  printf("\x1b[0;31m");
  puts("  [TESSIER-ASHPOOL SA] This system is beyond you.");
  puts("  [T-A] Final authentication required.");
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
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  init_vault();
  init_sessions();
  print_banner();
  format_log();
  authenticate();
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}