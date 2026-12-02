"""Bring the existing ArtPro+ v24 main window to foreground, restored (no relaunch)."""
import sys, time, win32gui, win32con, win32process, psutil, win32api

pid = int(sys.argv[1]) if len(sys.argv) > 1 else 8592
restore = '--restore' in sys.argv
found = []
def cb(hwnd, _):
    if not win32gui.IsWindowVisible(hwnd):
        return
    _, wp = win32process.GetWindowThreadProcessId(hwnd)
    if wp != pid:
        return
    if not win32gui.GetWindowText(hwnd):
        return
    found.append(hwnd)
win32gui.EnumWindows(cb, None)
if not found:
    raise SystemExit('no visible window for pid')
hwnd = found[0]
print('hwnd', hwnd, 'title', win32gui.GetWindowText(hwnd), 'placement', win32gui.GetWindowPlacement(hwnd)[1])
if restore and win32gui.GetWindowPlacement(hwnd)[1] == win32con.SW_SHOWMAXIMIZED:
    win32gui.ShowWindow(hwnd, win32con.SW_RESTORE)
    time.sleep(0.6)
    print('restored ->', win32gui.GetWindowPlacement(hwnd)[1], win32gui.GetWindowRect(hwnd))
fg = win32gui.GetForegroundWindow()
print('foreground before', fg, win32gui.GetWindowText(fg))
# Alt trick to satisfy foreground-lock rules
win32api.keybd_event(win32con.VK_MENU, 0, 0, 0)
win32api.keybd_event(win32con.VK_MENU, 0, win32con.KEYEVENTF_KEYUP, 0)
try:
    win32gui.ShowWindow(hwnd, win32con.SW_SHOW)
    win32gui.SetForegroundWindow(hwnd)
    print('SetForegroundWindow ok')
except Exception as e:
    print('SetForegroundWindow error:', e)
time.sleep(0.5)
fg = win32gui.GetForegroundWindow()
print('foreground after', fg, win32gui.GetWindowText(fg))
