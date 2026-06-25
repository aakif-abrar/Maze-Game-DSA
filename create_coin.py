from PIL import Image, ImageDraw, ImageFont
import os
import random

def ensure_dir(directory):
    if not os.path.exists(directory):
        os.makedirs(directory)

def hex_to_rgba(hex_code, alpha=255):
    hex_code = hex_code.lstrip('#')
    return tuple(int(hex_code[i:i+2], 16) for i in (0, 2, 4)) + (alpha,)

# --- UI ASSETS ---
def create_ui_assets():
    ensure_dir('assets')
    
    # 1. Top Bar (Wood)
    w, h = 800, 60
    img = Image.new('RGB', (w, h), (46, 34, 18))
    draw = ImageDraw.Draw(img)
    for _ in range(300):
        x, y = random.randint(0, w), random.randint(0, h)
        l = random.randint(10, 60)
        draw.line([x, y, x+l, y], fill=(60, 45, 25), width=1)
    draw.rectangle([0, h-4, w, h], fill=(218, 165, 32)) 
    img.save('assets/ui_topbar.png')

    # 2. Dialogue Box (Parchment)
    w, h = 400, 300
    img = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    draw.rectangle([10, 10, w, h], fill=(0, 0, 0, 100)) # Shadow
    draw.rectangle([0, 0, w-10, h-10], fill=(245, 245, 220), outline=(101, 67, 33), width=6)
    draw.rectangle([6, 6, w-16, 50], fill=(101, 67, 33)) # Header
    img.save('assets/ui_dialogue.png')

    # 3. Wide Button (Restart)
    w, h = 140, 50
    img = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    draw.rectangle([0, 0, w, h], fill=(80, 80, 80), outline=(200, 200, 200), width=3)
    draw.rectangle([3, 3, w-3, h/2], fill=(120, 120, 120))
    img.save('assets/button.png')

    # 4. Small Button (OK)
    w, h = 80, 40
    img = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    draw.rectangle([0, 0, w, h], fill=(50, 150, 50), outline=(100, 200, 100), width=2) # Green
    draw.rectangle([2, 2, w-2, h/2], fill=(80, 180, 80))
    img.save('assets/btn_ok.png')

    # 5. Info Icon (Stats)
    w, h = 40, 40
    img = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    draw.ellipse([2, 2, 38, 38], fill=(50, 50, 150), outline=(200, 200, 255), width=2)
    draw.rectangle([18, 10, 22, 30], fill=(255, 255, 255)) # 'i' body
    draw.ellipse([18, 6, 22, 9], fill=(255, 255, 255)) # 'i' dot
    img.save('assets/ui_icon.png')

# --- GAME ASSETS ---
def create_game_assets():
    ensure_dir('assets')

    # 1. Floor
    img = Image.new('RGB', (64, 64), (35, 35, 40))
    draw = ImageDraw.Draw(img)
    for _ in range(100):
        x, y = random.randint(0, 63), random.randint(0, 63)
        draw.point((x,y), fill=(50, 50, 60))
    img.save('assets/floor.png')

    # 2. Walls
    def draw_brick(draw, w, h):
        draw.rectangle([0, 0, w, h], fill=(80, 80, 85))
        draw.line([0,0,w,0], fill=(120,120,125), width=2)
        draw.line([0,h-1,w,h-1], fill=(40,40,45), width=2)
        draw.rectangle([0,0,w-1,h-1], outline=(10,10,15), width=1)

    img_h = Image.new('RGBA', (40, 12), (0,0,0,0))
    draw_brick(ImageDraw.Draw(img_h), 40, 12)
    img_h.save('assets/wall_h.png')

    img_v = Image.new('RGBA', (12, 40), (0,0,0,0))
    draw_brick(ImageDraw.Draw(img_v), 12, 40)
    img_v.save('assets/wall_v.png')

    img_p = Image.new('RGBA', (12, 12), (0,0,0,0))
    draw_brick(ImageDraw.Draw(img_p), 12, 12)
    img_p.save('assets/wall_post.png')

    # 3. Coins
    img = Image.new('RGBA', (192, 32), (0,0,0,0))
    draw = ImageDraw.Draw(img)
    widths = [1.0, 0.7, 0.2, 0.7, 1.0, 0.7]
    for i in range(6):
        cx, scale = i*32 + 16, widths[i]
        w = 24 * scale
        x0, x1 = cx - w/2, cx + w/2
        if scale < 0.9: draw.ellipse([x0+2, 4, x1+2, 28], fill=(218,165,32))
        draw.ellipse([x0, 4, x1, 28], fill=(255,215,0), outline=(139,69,19), width=2)
    img.save('assets/coin_sheet.png')

    # 4. Doors
    def draw_door_frame(draw):
        draw.rectangle([0,0,31,31], outline=(50,50,55), width=4)

    img_c = Image.new('RGBA', (32, 32), (0,0,0,0))
    dc = ImageDraw.Draw(img_c)
    dc.rectangle([4,4,27,27], fill=(101,67,33))
    dc.line([16,4,16,27], fill=(50,30,10), width=2)
    dc.rectangle([4,8,27,10], fill=(50,30,10))
    dc.ellipse([20,14,24,18], fill=(255,215,0))
    draw_door_frame(dc)
    img_c.save('assets/door_closed.png')

    img_o = Image.new('RGBA', (32, 32), (0,0,0,0))
    do = ImageDraw.Draw(img_o)
    do.rectangle([4,4,27,27], fill=(10,5,10))
    draw_door_frame(do)
    img_o.save('assets/door_open.png')

    print("ALL ASSETS GENERATED.")

if __name__ == "__main__":
    try:
        create_ui_assets(); create_game_assets()
    except Exception as e: print(f"Error: {e}")