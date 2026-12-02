"""Read-only UIA dump of ArtPro+ menus (no clicks). CAP-20261201-01.

Usage: python _read_menu_uia.py [name_filter]
Prints every UI element under every ArtPro+ top-level window (incl. popups)
with ControlType | Name | IsEnabled | BoundingRectangle | AutomationId.
"""
import sys
import uiautomation as auto

name_filter = sys.argv[1] if len(sys.argv) > 1 else None
auto.SetGlobalSearchTimeout(1.0)

root = auto.GetRootControl()
pid = None
for w in root.GetChildren():
    try:
        if w.ClassName and 'ArtPro' in (w.Name or ''):
            pass
    except Exception:
        pass

# locate ArtPro+ windows by process name
import subprocess
targets = []
for w in root.GetChildren():
    try:
        if w.ProcessId and w.Name and ('ArtPro' in (w.Name or '') or 'test_input' in (w.Name or '')):
            targets.append(w)
    except Exception:
        continue

if not targets:
    print('NO ARTPRO+ TOP-LEVEL WINDOW FOUND')
    raise SystemExit(1)

for t in targets:
    print(f'== TOPLEVEL name={t.Name!r} class={t.ClassName!r} pid={t.ProcessId} rect={t.BoundingRectangle}')

def walk(ctrl, depth, max_depth=7):
    if depth > max_depth:
        return
    try:
        children = ctrl.GetChildren()
    except Exception:
        return
    for c in children:
        try:
            nm = c.Name or ''
            ct = c.ControlTypeName
            en = c.IsEnabled
            rect = c.BoundingRectangle
            aid = ''
            try:
                aid = c.AutomationId or ''
            except Exception:
                pass
            if name_filter and name_filter.lower() not in nm.lower():
                # still descend
                walk(c, depth + 1, max_depth)
                continue
            print(f'{"  " * depth}{ct} | {nm!r} | enabled={en} | rect=({rect.left},{rect.top},{rect.right},{rect.bottom}) | aid={aid!r}')
        except Exception as e:
            print(f'{"  " * depth}<ERR {e}>')
        walk(c, depth + 1, max_depth)

for t in targets:
    print('---- tree ----')
    walk(t, 0)
