void FUN_00401180(char *param_1,char **param_2,int param_3)
{
  strtoul(param_1,param_2,param_3);
  return;
}

void print_routes(void)
{
  long lVar1;
  long in_FS_OFFSET;
  uint local_14;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  for (local_14 = 0; local_14 < route_count; local_14 = local_14 + 1) {
    printf("[MAELCUM] Route %u: %s via %s (%u hops)\n",
           (ulong)*(uint *)(routing_table + (ulong)local_14 * 0x28),
           (ulong)local_14 * 0x28 + 0x4040a8,(ulong)local_14 * 0x28 + 0x4040b8,
           (ulong)*(uint *)(routing_table + (ulong)local_14 * 0x28 + 4));
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void relay_data(void)
{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  long in_FS_OFFSET;
  char local_38 [6];
  undefined1 auStack_32 [34];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[MAELCUM] Send it: ");
  fflush(stdout);
  read(0,local_38,0x40);
  iVar1 = strncmp(local_38,"RELAY:",6);
  if (iVar1 == 0) {
    uVar2 = FUN_00401180(auStack_32,0,10);
    if (uVar2 < 0x200) {
      printf("[MAELCUM] Ready for %u bytes: ",(ulong)uVar2);
      fflush(stdout);
      uVar3 = read(0,relay_buf,(ulong)uVar2);
      relay_len = (undefined4)uVar3;
      printf("[MAELCUM] Relayed %u bytes.\n",uVar3 & 0xffffffff);
    }
  }
  else {
    puts("[MAELCUM] Unknown command.");
  }
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void relay_status(void)
{
  size_t sVar1;
  long in_FS_OFFSET;
  long local_60;
  char local_58 [72];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[MAELCUM] Tag this relay (who\'s asking?): ");
  fflush(stdout);
  local_60 = read(0,local_58,0x3f);
  if (local_60 < 0) {
    local_60 = 0;
  }
  local_58[local_60] = '\0';
  sVar1 = strcspn(local_58,"\n");
  local_58[sVar1] = '\0';
  printf("[MAELCUM] Logging relay tag: ");
  printf(local_58);
  putchar(10);
  fflush(stdout);
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void add_route(char *param_1,char *param_2,undefined4 param_3)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  if (route_count < 8) {
    strncpy(routing_table + (ulong)route_count * 0x28 + 8,param_1,0xf);
    strncpy(routing_table + (ulong)route_count * 0x28 + 0x18,param_2,0xf);
    *(undefined4 *)(routing_table + (ulong)route_count * 0x28 + 4) = param_3;
    *(uint *)(routing_table + (ulong)route_count * 0x28) = route_count;
    route_count = route_count + 1;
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
  printf("\x1b[0;33m");
  puts("  [ZION] Maelcum speaks.");
  puts(&DAT_00402038);
  printf("\x1b[0m");
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void init_routing(void)
{
  long lVar1;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  memset(routing_table,0,0x140);
  memset(relay_buf,0,0x200);
  strncpy(routing_table + 8,"ZION",0xf);
  strncpy(routing_table + 0x18,"MAELCUM",0xf);
  routing_table._4_4_ = 1;
  route_count = 1;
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
  init_routing();
  print_banner();
  add_route("FREESIDE","GATEWAY_3",3);
  add_route("VILLA_STRAYLIGHT","TESSIER_GW",5);
  relay_status();
  relay_data();
  print_routes();
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}