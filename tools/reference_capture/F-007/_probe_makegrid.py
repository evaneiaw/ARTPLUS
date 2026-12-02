"""CAP-20261201-01 probe: save screenshot + read IsEnabled of Prepress > Step & Repeat > Make Grid.

Usage: python _probe_makegrid.py <out.png> [label]
Read-only (screenshot + UIA read). Menu must already be open.
"""
import sys
import uiautomation as auto
from PIL import ImageGrab

out = sys.argv[1]
label = sys.argv[2] if len(sys.argv) > 2 else ''
auto.SetGlobalSearchTimeout(1.0)

ImageGrab.grab(all_screens=False).save(out)

root = auto.GetRootControl()
found = []


def walk(c, d=0):
    if d > 9:
        return
    try:
        children = c.GetChildren()
    except Exception:
        return
    for ch in children:
        try:
            nm = ch.Name or ''
            aid = getattr(ch, 'AutomationId', '') or ''
            if nm == 'Make Grid' or aid == 'prepress.makegrid':
                found.append(ch)
        except Exception:
            pass
        walk(ch, d + 1)


for w in root.GetChildren():
    walk(w)

print(f'LABEL={label}')
for f in found:
    r = f.BoundingRectangle
    print(f"MAKEGRID name={f.Name!r} aid={f.AutomationId!r} enabled={f.IsEnabled} "
          f"type={f.ControlTypeName} rect=({r.left},{r.top},{r.right},{r.bottom})")
if not found:
    print('MAKEGRID NOT FOUND (menu not open?)')
print(f'SHOT={out}')
