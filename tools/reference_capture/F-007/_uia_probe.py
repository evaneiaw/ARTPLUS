"""CAP-20261201-01: deterministic Prepress > Step & Repeat > Make Grid probe (UIA only).

Usage:
  python _uia_probe.py <out.png> <label> [--keep-open]

Focuses the ArtPro+ main window, closes any open menu (Esc), opens
Prepress -> Step & Repeat, reads the Make Grid MenuItem state, saves a
screenshot of the open menu, then closes menus with Esc.

Prints: label, enabled state, rect, automationId, plus enabled state of every
item in the Prepress menu and in the Step & Repeat flyout (for comparison).
"""
import sys
import time

import uiautomation as auto

out = sys.argv[1]
label = sys.argv[2] if len(sys.argv) > 2 else ''
keep_open = '--keep-open' in sys.argv

auto.SetGlobalSearchTimeout(1.5)

# --- locate ArtPro+ main window -------------------------------------------------
root = auto.GetRootControl()
main = None
for w in root.GetChildren():
    try:
        if w.ProcessId and 'ArtPro+' in (w.Name or '') and 'pdf' in (w.Name or ''):
            main = w
            break
    except Exception:
        continue
if main is None:
    for w in root.GetChildren():
        try:
            if 'ArtPro+' in (w.Name or ''):
                main = w
                break
        except Exception:
            continue
if main is None:
    raise SystemExit('ArtPro+ main window not found')

main.SetFocus()
time.sleep(0.4)
if '--no-esc' not in sys.argv:
    auto.SendKeys('{ESC}', waitTime=0.2)
    auto.SendKeys('{ESC}', waitTime=0.4)


def find_menu_item(name, top, depth=0):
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
        r = find_menu_item(name, c, depth + 1)
        if r is not None:
            return r
    return None


def dump_menu(menu, indent='    '):
    rows = []
    try:
        for c in menu.GetChildren():
            try:
                nm = c.Name or ''
                if c.ControlTypeName in ('MenuItemControl', 'SeparatorControl'):
                    rows.append(f"{indent}{c.ControlTypeName} {nm!r} enabled={c.IsEnabled}")
            except Exception:
                continue
    except Exception:
        pass
    return rows


prepress = find_menu_item('Prepress', main)
if prepress is None:
    raise SystemExit('Prepress MenuItem not found')
prepress.Click()
time.sleep(0.8)

# Prepress MenuControl is the child MenuControl of the Prepress MenuItem
prepress_menu = None
for c in prepress.GetChildren():
    if c.ControlTypeName == 'MenuControl':
        prepress_menu = c
        break
lines = []
if prepress_menu is not None:
    lines.append('PREPRESS MENU ITEMS:')
    lines.extend(dump_menu(prepress_menu))

step = find_menu_item('Step & Repeat', main)
if step is None:
    raise SystemExit('Step & Repeat MenuItem not found (Prepress menu open?)')
step.Click()
time.sleep(0.8)

makegrid = find_menu_item('Make Grid', main)
shot = auto.GetRootControl()
import PIL.ImageGrab as IG
IG.grab(all_screens=False).save(out)

print(f'LABEL={label}')
if makegrid is None:
    print('MAKEGRID NOT FOUND')
else:
    r = makegrid.BoundingRectangle
    print(f"MAKEGRID name={makegrid.Name!r} aid={getattr(makegrid,'AutomationId','')!r} "
          f"enabled={makegrid.IsEnabled} type={makegrid.ControlTypeName} "
          f"rect=({r.left},{r.top},{r.right},{r.bottom})")
    # flyout items (siblings of Make Grid inside its MenuControl)
    try:
        parent = makegrid.GetParentControl()
        print('STEP&REPEAT FLYOUT ITEMS:')
        for line in dump_menu(parent, indent='    '):
            print(line)
    except Exception as e:
        print('flyout dump error', e)
for line in lines:
    print(line)
print(f'SHOT={out}')

if not keep_open:
    auto.SendKeys('{ESC}', waitTime=0.2)
    auto.SendKeys('{ESC}', waitTime=0.2)
