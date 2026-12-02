import sys
import pytesseract
from PIL import Image

path = sys.argv[1]
img = Image.open(path)
print('size', img.size)
print(pytesseract.image_to_string(img, lang='eng'))
