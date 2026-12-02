"""Probe ArtPro+ window state for CAP-20261126-02 (no GUI changes)."""
import psutil, win32gui, win32con, win32process

for proc in psutil.process_iter(['pid', 'name', 'exe']):
    try:
        if proc.info['name'] == 'ArtPro+.exe':
            pid = proc.info['pid']
            exe = proc.info['exe']
            wins = []
            def cb(hwnd, _):
                if not win32gui.IsWindowVisible(hwnd):
                    return
                _, wp = win32process.GetWindowThreadProcessId(hwnd)
                if wp != pid:
                    return
                title = win32gui.GetWindowText(hwnd)
                rect = win32gui.GetWindowRect(hwnd)
                pl = win32gui.GetWindowPlacement(hwnd)
                wins.append((hwnd, title, rect, pl[1], win32gui.IsIconic(hwnd)))
            win32gui.EnumWindows(cb, None)
            print(f'pid={pid} exe={exe}')
            for hwnd, title, rect, showcmd, iconic in wins:
                print(f'  hwnd={hwnd} title={title!r} rect={rect} showcmd={showcmd} minimized={iconic}')
    except Exception as e:
        print('ERR', e)
