"""Dump one ArtPro+ top-level menu (UIA click) + screenshot. CAP-20261201-01.

Usage: python _uia_menu_dump.py <MenuName> <out.png>
"""
import sys
import time

import PIL.ImageGrab as IG
import uiautomation as auto

menu_name = sys.argv[1]
out = sys.argv[2]
auto.SetGlobalSearchTimeout(1.5)

root = auto.GetRootControl()
main = None
for w in root.GetChildren():
    try:
        if 'ArtPro+' in (w.Name or ''):
            main = w
            break
    except Exception:
        continue
if main is None:
    raise SystemExit('ArtPro+ window not found')

main.SetFocus()
time.sleep(0.3)
auto.SendKeys('{ESC}', waitTime=0.2)
auto.SendKeys('{ESC}', waitTime=0.3)


def find(name, top, depth=0):
    if depth > 6:
        return None
    try:
        children = top.GetChildren()
    except Exception:
        return None
    for c in children:
        try:
            if c.ControlTypeName == 'MenuItemControl' and (c.Name or '') == name:
                return c
        except Exception:
            pass
        r = find(name, c, depth + 1)
        if r is not None:
            return r
    return None


mi = find(menu_name, main)
if mi is None:
    raise SystemExit(f'menu {menu_name!r} not found')
mi.Click()
time.sleep(0.8)
IG.grab(all_screens=False).save(out)
print(f'MENU {menu_name!r} enabled={mi.IsEnabled}')
for c in mi.GetChildren():
    try:
        if c.ControlTypeName == 'MenuControl':
            for it in c.GetChildren():
                try:
                    print(f"  {it.ControlTypeName} {it.Name!r} enabled={it.IsEnabled} aid={getattr(it,'AutomationId','')!r}")
                except Exception:
                    pass
    except Exception:
        pass
print(f'SHOT={out}')
auto.SendKeys('{ESC}', waitTime=0.2)
