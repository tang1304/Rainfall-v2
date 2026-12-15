undefined8 read_header(int *param_1)
{
  long lVar1;
  int iVar2;
  undefined8 uVar3;
  long in_FS_OFFSET;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[SPRAWL] Header (hex): ");
  fflush(stdout);
  iVar2 = __isoc99_scanf("%x %hx %hx",param_1,param_1 + 1,(long)param_1 + 6);
  if (iVar2 == 3) {
    if (*param_1 == -0x21524111) {
      uVar3 = 0;
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  else {
    uVar3 = 0xffffffff;
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}

void dump_packets(void)
{
  long lVar1;
  long in_FS_OFFSET;
  uint local_14;
  
  lVar1 = *(long *)(in_FS_OFFSET + 0x28);
  for (local_14 = 0; local_14 < packet_count; local_14 = local_14 + 1) {
    printf("[SPRAWL] Packet %u: count=%u block_size=%u checksum=%08x\n",(ulong)local_14,
           (ulong)*(ushort *)(packets + (ulong)local_14 * 0x18 + 4),
           (ulong)*(ushort *)(packets + (ulong)local_14 * 0x18 + 6),
           (ulong)*(uint *)(packets + (ulong)local_14 * 0x18 + 8));
  }
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void process_packet(void)
{
  ushort uVar1;
  int iVar2;
  ulong uVar3;
  long in_FS_OFFSET;
  undefined4 local_64;
  ushort uStack_60;
  short sStack_5e;
  uint local_5c;
  undefined1 local_58 [72];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  iVar2 = read_header(&local_64);
  if (iVar2 < 0) {
    puts("[SPRAWL] Invalid header.");
  }
  else {
    uVar1 = sStack_5e * uStack_60;
    if (uVar1 < 0x41) {
      uVar3 = (ulong)uStack_60;
      printf("[SPRAWL] Transmit (%u bytes): ",(ulong)uVar1);
      fflush(stdout);
      getchar();
      fread(local_58,1,uVar3,stdin);
      if (0x40 < uVar1) {
        uVar1 = 0x40;
      }
      local_5c = calc_checksum(local_58,uVar1);
      if (packet_count < 0x20) {
        uVar3 = (ulong)packet_count;
        *(ulong *)(packets + uVar3 * 0x18) = CONCAT26(sStack_5e,CONCAT24(uStack_60,local_64));
        *(uint *)(packets + uVar3 * 0x18 + 8) = local_5c;
        *(undefined8 *)(packets + (ulong)packet_count * 0x18 + 0x10) = 0;
        packet_count = packet_count + 1;
      }
      printf("[SPRAWL] Packet %u received. Checksum: %08x\n",(ulong)(packet_count - 1),
             (ulong)local_5c);
    }
    else {
      puts("[SPRAWL] Frame too large for relay buffer.");
    }
  }
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

void route_tag(void)
{
  char *pcVar1;
  long in_FS_OFFSET;
  char local_98 [136];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  printf("[SPRAWL] Route tag: ");
  fflush(stdout);
  pcVar1 = fgets(local_98,0x80,stdin);
  if (pcVar1 != (char *)0x0) {
    printf("[SPRAWL] Routing via ");
    printf(local_98);
    fflush(stdout);
  }
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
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
  printf("\x1b[0;36m");
  puts("  [THE SPRAWL] BostonAtlantaNewYork online.");
  puts("  [SPRAWL] Packet relay node v4.2");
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
  print_banner();
  route_tag();
  process_packet();
  dump_packets();
  if (lVar1 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}