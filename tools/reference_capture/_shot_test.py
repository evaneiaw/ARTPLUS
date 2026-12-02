import subprocess, time, os, re
import pytesseract
from PIL import Image
import numpy as np

def capture_full_screenshot(path):
    # Use Windows GDI via Python - need to run under Windows
    import ctypes
    from ctypes import windll, wintypes, POINTER, byref, Structure, c_int, c_long, c_uint, c_wchar, c_char
    user32 = windll.user32
    gdi32 = windll.gdi32
    
    # Create DC
    hdc = user32.CreateDCW(None, None, None, None)
    hdc2 = user32.CreateCompatibleDC(hdc, 1920, 1080)
    hbm = user32.CreateDIBSection(hdc, 1920, 1080, 0, None, 0, None)
    # Actually simpler: use BitBlt from screen DC
    
    # Create memory DC
    memdc = user32.CreateCompatibleDC(hdc)
    screen = user32.CreateCompatibleDC(hdc)
    bitmap = user32.CreateDIBSection(hdc, 1920, 1080, 0, None, 0, None)
    pbitmap = byref(bitmap)
    user32.SelectObject(memdc, bitmap)
    user32.SelectObject(screen, bitmap)
    user32.BitBlt(memdc, 0, 0, 1920, 1080, screen, 0, 0, 0xC0, byref(None))  # SRCAND not right; use SRCCOPY
    # Actually BitBlt with flags SRCCOPY = 0x00C0? No: SRCCOPY = 0xF0000
    user32.BitBlt(memdc, 0, 0, 1920, 1080, screen, 0, 0, 0xF000, byref(None))
    user32.BitBlt(memdc, 0, 0, 1920, 1080, screen, 0, 0, 0xF000, byref(None))
    return None

# Fallback: use PowerShell's CopyFromScreen via a script
print("use subprocess approach instead")
