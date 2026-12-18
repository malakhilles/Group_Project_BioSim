"""
pack.py
Packs the website game into ONE file, dist/BioSimOR.html, that you can send to a friend.
They double-click it and play: no install, no internet, no other files.

Everything goes inside the file:
  - the C++ engine (biosim.js, already one file with the WebAssembly inside)
  - monitor.js, game.js and style.css
  - the pictures, as WebP (the pixel-art doctor stays lossless so it stays sharp)
  - the fonts: Pixelify Sans, and Noto Sans TC cut down to only the Chinese
    characters the game uses (both fonts are free under the SIL Open Font License)

How to run it (from the repository folder):
    pip install fonttools          (only once)
    python web/pack.py

The first run downloads the two fonts from Google Fonts on GitHub into web/.fontcache/.
Run it again after changing the game (or after rebuilding biosim.js) to make a new file.
"""

import base64
import glob
import io
import os
import re
import sys
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT_DIR = os.path.join(HERE, 'dist')
OUT = os.path.join(OUT_DIR, 'BioSimOR.html')
CACHE = os.path.join(HERE, '.fontcache')

FONTS = {
    'pixelify.ttf': 'https://github.com/google/fonts/raw/main/ofl/pixelifysans/PixelifySans%5Bwght%5D.ttf',
    'notosanstc.ttf': 'https://github.com/google/fonts/raw/main/ofl/notosanstc/NotoSansTC%5Bwght%5D.ttf',
}

# pictures that must stay sharp (pixel art shown with image-rendering: pixelated)
LOSSLESS = {'doctor.png'}

try:
    from fontTools import subset
    from fontTools.ttLib import TTFont
    from PIL import Image
except ImportError:
    sys.exit('Please install the tools first:  pip install fonttools pillow')


def read(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def data_uri(mime, raw):
    return 'data:' + mime + ';base64,' + base64.b64encode(raw).decode('ascii')


# ---------- fonts ----------

def font_file(name):
    os.makedirs(CACHE, exist_ok=True)
    path = os.path.join(CACHE, name)
    if not os.path.exists(path):
        print('Downloading', name, '...')
        urllib.request.urlretrieve(FONTS[name], path)
    return path


def cut_font(name, keep_text=None):
    """Return the font as WOFF bytes; keep_text = keep only these characters."""
    font = TTFont(font_file(name))
    opts = subset.Options()
    opts.flavor = 'woff'
    opts.layout_features = ['*']
    opts.name_IDs = ['*']
    opts.notdef_outline = True
    sub = subset.Subsetter(opts)
    if keep_text:
        sub.populate(text=keep_text)
    else:
        sub.populate(unicodes=list(font.getBestCmap().keys()))
    sub.subset(font)
    font.flavor = 'woff'
    buf = io.BytesIO()
    font.save(buf)
    return buf.getvalue()


def game_characters():
    """Every character the game can show: the engine's C++ text and the web files."""
    files = glob.glob(os.path.join(ROOT, '*.cpp')) + glob.glob(os.path.join(ROOT, '*.h'))
    files += [os.path.join(HERE, n) for n in ('game.js', 'monitor.js', 'index.html')]
    text = ''.join(read(f) for f in files)
    chars = set(c for c in text if ord(c) > 127)
    chars.update(chr(i) for i in range(32, 127))
    return ''.join(sorted(chars))


def font_css():
    pixel = cut_font('pixelify.ttf')
    noto = cut_font('notosanstc.ttf', game_characters())
    print('Fonts: Pixelify Sans %d KB, Noto Sans TC (game characters only) %d KB' % (len(pixel) // 1024, len(noto) // 1024))
    return (
        "@font-face { font-family: 'Pixelify Sans'; font-weight: 400 700; font-display: block; "
        "src: url(" + data_uri('font/woff', pixel) + ") format('woff'); }\n"
        "@font-face { font-family: 'Noto Sans TC'; font-weight: 100 900; font-display: block; "
        "src: url(" + data_uri('font/woff', noto) + ") format('woff'); }\n"
    )


# ---------- pictures ----------

def picture_uri(name):
    im = Image.open(os.path.join(HERE, 'assets', name))
    buf = io.BytesIO()
    if name in LOSSLESS:
        im.save(buf, 'WEBP', lossless=True, method=6)
    else:
        im.save(buf, 'WEBP', quality=92, method=6)
    return data_uri('image/webp', buf.getvalue())


def inline_pictures(text, cache):
    def swap(m):
        name = m.group(1)
        if name not in cache:
            cache[name] = picture_uri(name)
        return cache[name]
    return re.sub(r'assets/([\w-]+\.png)', swap, text)


# ---------- the page ----------

def inline_script(js):
    # "</script" inside the code would end the <script> tag early
    return '<script>\n' + js.replace('</script', '<\\/script') + '\n</script>'


def main():
    page = read(os.path.join(HERE, 'index.html'))
    pictures = {}

    # Google Fonts links -> fonts inside the file
    page = re.sub(r'<link rel="preconnect"[^>]*>\n', '', page)
    page = re.sub(r'<link href="https://fonts\.googleapis\.com[^>]*>\n', '', page)

    css = inline_pictures(read(os.path.join(HERE, 'style.css')), pictures)
    page = page.replace('<link rel="stylesheet" href="style.css">',
                        '<style>\n' + font_css() + css + '\n</style>')

    for name in ('biosim.js', 'monitor.js', 'game.js'):
        tag = '<script src="%s"></script>' % name
        if tag not in page:
            sys.exit('Could not find ' + tag + ' in index.html')
        js = inline_pictures(read(os.path.join(HERE, name)), pictures)
        page = page.replace(tag, inline_script(js))

    page = inline_pictures(page, pictures)
    left = re.findall(r'(?:src|href)="(?!data:|#)[^"]+"', page)
    if left:
        sys.exit('These files are still outside the page: ' + ', '.join(left))

    os.makedirs(OUT_DIR, exist_ok=True)
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
        f.write(page)
    print('Pictures:', ', '.join(sorted(pictures)))
    print('Made %s (%.1f MB). Send this one file; it opens in any web browser.' % (OUT, os.path.getsize(OUT) / 1048576))


if __name__ == '__main__':
    main()
