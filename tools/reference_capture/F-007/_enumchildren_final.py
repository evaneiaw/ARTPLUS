"""Final F-007 attempt: enumerate children of every ArtPro+ v24 HWND (PID 8592).
Reads Win32 class/window text/rect/visibility + style. No GUI changes.
"""
import sys
import win32gui
import win32con
import win32process
import psutil

PID = 8592
targets = []
def top(hwnd, _):
    _, pid = win32process.GetWindowThreadProcessId(hwnd)
    if pid != PID:
        return
    title = win32gui.GetWindowText(hwnd)
    cls = win32gui.GetClassName(hwnd)
    rect = win32gui.GetWindowRect(hwnd)
    style = win32gui.GetWindowLong(hwnd, win32con.GWL_STYLE)
    targets.append((hwnd, title, cls, rect, style, win32gui.IsWindowVisible(hwnd)))
win32gui.EnumWindows(top, None)

def walk(hwnd, depth=0, prefix=""):
    out = []
    def cb(child, _):
        try:
            txt = win32gui.GetWindowText(child)
            cls = win32gui.GetClassName(child)
            rect = win32gui.GetWindowRect(child)
            style = win32gui.GetWindowLong(child, win32con.GWL_STYLE)
            out.append((depth, child, txt, cls, rect, bool(style & win32con.WS_VISIBLE), style))
            out.extend(walk(child, depth + 1, prefix))
        except Exception as exc:
            out.append((depth, child, '<ERR>', str(exc), (0, 0, 0, 0), False, 0))
    try:
        win32gui.EnumChildWindows(hwnd, cb, None)
    except Exception as exc:
        out.append((depth, -1, '<ENUMERR>', str(exc), (0, 0, 0, 0), False, 0))
    return out

for hwnd, title, cls, rect, style, visible in targets:
    print(f"TOP hwnd={hwnd} title={title!r} class={cls!r} rect={rect} visible={visible} style=0x{style:08X}")
    for d, ch, txt, ccls, crect, vis, cstyle in walk(hwnd):
        print(f"  {'  '*d}CH hwnd={ch} text={txt!r} class={ccls!r} rect={crect} vis={vis} style=0x{cstyle:08X}")
