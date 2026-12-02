param(
  [string]$Keys = '',      # ex.: "ctrl+o", "enter", "esc", "ctrl+a"
  [string]$Text = ''       # texto a digitar (SendKeys)
)
# Injeta teclado via SendInput local (o MCP pc-control nao entregou eventos nesta instancia).
Add-Type -AssemblyName System.Windows.Forms
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class KIn {
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, IntPtr extra);
  [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint mapType);
  public const uint KEYUP = 0x0002;
  public static void Down(byte vk) { keybd_event(vk, (byte)MapVirtualKey(vk, 0), 0, IntPtr.Zero); }
  public static void Up(byte vk) { keybd_event(vk, (byte)MapVirtualKey(vk, 0), KEYUP, IntPtr.Zero); }
  public static void Tap(byte vk) { Down(vk); System.Threading.Thread.Sleep(60); Up(vk); }
}
"@
$map = @{
  'ctrl'=0x11; 'shift'=0x10; 'alt'=0x12; 'win'=0x5B;
  'enter'=0x0D; 'return'=0x0D; 'esc'=0x1B; 'escape'=0x1B; 'tab'=0x09; 'space'=0x20;
  'backspace'=0x08; 'delete'=0x2E; 'del'=0x2E; 'up'=0x26; 'down'=0x28; 'left'=0x25; 'right'=0x27;
  'home'=0x24; 'end'=0x23; 'pageup'=0x21; 'pagedown'=0x22; 'f1'=0x70; 'f2'=0x71; 'f3'=0x72;
  'a'=0x41;'b'=0x42;'c'=0x43;'d'=0x44;'e'=0x45;'f'=0x46;'g'=0x47;'h'=0x48;'i'=0x49;'j'=0x4A;
  'k'=0x4B;'l'=0x4C;'m'=0x4D;'n'=0x4E;'o'=0x4F;'p'=0x50;'q'=0x51;'r'=0x52;'s'=0x53;'t'=0x54;
  'u'=0x55;'v'=0x56;'w'=0x57;'x'=0x58;'y'=0x59;'z'=0x5A;
  '0'=0x30;'1'=0x31;'2'=0x32;'3'=0x33;'4'=0x34;'5'=0x35;'6'=0x36;'7'=0x37;'8'=0x38;'9'=0x39;
  'plus'=0xBB; 'minus'=0xBD; 'comma'=0xBC; 'period'=0xBE; 'slash'=0xBF
}
# ---- hotkey ----
if ($Keys -ne '') {
  $parts = $Keys.ToLower().Split('+')
  $vks = @()
  foreach ($p in $parts) { if ($map.ContainsKey($p)) { $vks += $map[$p] } else { Write-Output "UNKNOWN_KEY|$p"; exit 2 } }
  foreach ($vk in $vks) { [KIn]::Down([byte]$vk); Start-Sleep -Milliseconds 40 }
  Start-Sleep -Milliseconds 60
  [array]::Reverse($vks)
  foreach ($vk in $vks) { [KIn]::Up([byte]$vk); Start-Sleep -Milliseconds 40 }
  Write-Output "KEYS|$Keys"
}
# ---- texto ----
if ($Text -ne '') {
  Start-Sleep -Milliseconds 150
  [System.Windows.Forms.SendKeys]::SendWait($Text)
  Write-Output "TEXT|$Text"
}
exit 0
