import os
from PIL import Image, ImageDraw, ImageOps, ImageFilter, ImageChops # Added ImageChops

# ==========================================
# CONFIGURATION & PALETTE
# ==========================================

# Output directory (Subfolder as requested)
OUTPUT_DIR = os.path.join("assets", "player")

# Dimensions for a single sprite frame
FRAME_WIDTH = 32
FRAME_HEIGHT = 48
SCALE = 2 # Scaling factor to create 'chunky' pixel art look

# Color Palette
Colors = {
    'outline': (30, 20, 30, 255), # Very dark purple/black for outlines
    'skin': (245, 200, 160, 255),
    'skin_shadow': (210, 160, 120, 255),
    'hair_main': (220, 190, 60, 255), # Blonde
    'hair_shadow': (170, 140, 40, 255),
    'hair_highlight': (245, 220, 100, 255),
    'shirt_main': (50, 110, 50, 255), # Greenish
    'shirt_shadow': (30, 70, 30, 255),
    'pants_main': (130, 60, 130, 255), # Purple
    'pants_shadow': (90, 40, 90, 255),
    'eyes': (40, 30, 40, 255),
    'clear': (0, 0, 0, 0)
}

# ==========================================
# HELPER FUNCTIONS FOR PROCEDURAL DRAWING
# ==========================================

def create_blank_layer():
    """Creates a transparent image for a specific body part layer."""
    return Image.new('RGBA', (FRAME_WIDTH, FRAME_HEIGHT), Colors['clear'])

def draw_rect_pixel(draw_obj, x, y, w, h, color):
    """
    Draws a rectangle that aligns with our internal 'chunky pixel' scale grid.
    Inputs are in 'units', multiplied by SCALE for actual pixels.
    """
    sx = x * SCALE
    sy = y * SCALE
    sw = w * SCALE
    sh = h * SCALE
    # Adjust bottom/right coordinates because PIL rectangle includes top-left but excludes bottom-right
    draw_obj.rectangle((sx, sy, sx + sw - 1, sy + sh - 1), fill=color)

def apply_outline(layer_img, color):
    """Add a basic 1-pixel outline around opaque parts of a layer."""
    # Find opaque areas
    mask = layer_img.split()[3].point(lambda x: 255 if x > 0 else 0, mode='1')
    
    # Dilate the mask to find outline area
    dilated = mask.filter(ImageFilter.MaxFilter(3)) 
    
    # Subtract original mask to get just the edge using ImageChops (Fixed)
    outline_mask = ImageChops.subtract(dilated, mask)
    
    outline_layer = Image.new('RGBA', layer_img.size, color)
    outline_layer.putalpha(outline_mask)
    
    # Composite original on top of outline
    final = Image.alpha_composite(outline_layer, layer_img)
    return final

# ==========================================
# CORE GENERATOR CLASS
# ==========================================

class PlayerGenerator:
    def __init__(self):
        self.ensure_output_dir()

    def ensure_output_dir(self):
        if not os.path.exists(OUTPUT_DIR):
            os.makedirs(OUTPUT_DIR)

    # --- DRAWING COMPONENT PARTS ---

    def draw_head_base(self, draw, direction):
        draw_rect_pixel(draw, 4, 3, 8, 7, Colors['skin'])
        draw_rect_pixel(draw, 5, 9, 6, 1, Colors['skin_shadow'])

        if direction == 'side':
             draw_rect_pixel(draw, 8, 6, 1, 2, Colors['skin'])
             draw_rect_pixel(draw, 9, 6, 1, 2, Colors['skin_shadow'])

    def draw_eyes(self, draw, direction):
        if direction == 'down':
            draw_rect_pixel(draw, 5, 6, 2, 2, Colors['eyes'])
            draw_rect_pixel(draw, 9, 6, 2, 2, Colors['eyes'])
        elif direction == 'side':
             draw_rect_pixel(draw, 4, 6, 1, 2, Colors['eyes'])

    def draw_hair(self, draw, direction):
        c_main = Colors['hair_main']
        c_shadow = Colors['hair_shadow']
        c_high = Colors['hair_highlight']

        if direction in ['down', 'side']:
            draw_rect_pixel(draw, 3, 1, 10, 3, c_main)
            draw_rect_pixel(draw, 4, 0, 8, 1, c_main)
            draw_rect_pixel(draw, 5, 1, 4, 1, c_high)
            draw_rect_pixel(draw, 2, 2, 2, 4, c_main)
            draw_rect_pixel(draw, 12, 2, 2, 4, c_main)
            draw_rect_pixel(draw, 1, 3, 2, 3, c_shadow)
            draw_rect_pixel(draw, 13, 3, 2, 3, c_shadow)

            if direction == 'down':
                draw_rect_pixel(draw, 4, 3, 8, 2, c_main)
                draw_rect_pixel(draw, 5, 4, 6, 1, c_shadow)
            elif direction == 'side':
                 draw_rect_pixel(draw, 1, 2, 4, 5, c_main)
                 draw_rect_pixel(draw, 0, 3, 2, 4, c_shadow)

        elif direction == 'up':
            draw_rect_pixel(draw, 3, 1, 10, 7, c_main)
            draw_rect_pixel(draw, 4, 0, 8, 1, c_main)
            draw_rect_pixel(draw, 2, 3, 12, 6, c_main)
            draw_rect_pixel(draw, 3, 8, 10, 2, c_shadow)
            draw_rect_pixel(draw, 5, 9, 6, 1, c_shadow)

    def draw_torso_clothes(self, draw, direction):
        draw_rect_pixel(draw, 4, 10, 8, 6, Colors['shirt_main'])
        if direction == 'down':
             draw_rect_pixel(draw, 4, 14, 8, 2, Colors['shirt_shadow'])
        draw_rect_pixel(draw, 4, 16, 8, 1, Colors['outline'])
        draw_rect_pixel(draw, 4, 17, 8, 2, Colors['pants_main'])

    def draw_limbs(self, skin_draw, clothes_draw, direction, frame_idx):
        leg_offset_y = 0
        if frame_idx != 0:
             leg_offset_y = -1

        if direction in ['down', 'up']:
            draw_rect_pixel(clothes_draw, 2, 10, 2, 4, Colors['shirt_main'])
            draw_rect_pixel(clothes_draw, 3, 13, 1, 1, Colors['shirt_shadow'])
            draw_rect_pixel(clothes_draw, 12, 10, 2, 4, Colors['shirt_main'])
            draw_rect_pixel(clothes_draw, 12, 13, 1, 1, Colors['shirt_shadow'])
            
            if direction == 'down':
                 draw_rect_pixel(skin_draw, 2, 14, 2, 3, Colors['skin'])
                 draw_rect_pixel(skin_draw, 12, 14, 2, 3, Colors['skin'])

            left_leg_y = 19 + leg_offset_y if frame_idx != 2 else 18
            right_leg_y = 19 + leg_offset_y if frame_idx != 1 else 18
            
            draw_rect_pixel(clothes_draw, 5, left_leg_y, 3, 3, Colors['pants_main'])
            draw_rect_pixel(clothes_draw, 5, left_leg_y+2, 3, 1, Colors['pants_shadow'])
            draw_rect_pixel(clothes_draw, 5, left_leg_y+3, 3, 2, Colors['outline'])

            draw_rect_pixel(clothes_draw, 8, right_leg_y, 3, 3, Colors['pants_main'])
            draw_rect_pixel(clothes_draw, 8, right_leg_y+2, 3, 1, Colors['pants_shadow'])
            draw_rect_pixel(clothes_draw, 8, right_leg_y+3, 3, 2, Colors['outline'])

        elif direction == 'side':
            body_shift_x = 2
            arm_angle = 0 
            if frame_idx == 1: arm_angle = 1
            if frame_idx == 2: arm_angle = -1

            sleeve_x = 4 + body_shift_x + (arm_angle * 2)
            draw_rect_pixel(clothes_draw, sleeve_x, 10, 3, 4, Colors['shirt_main'])
            hand_x = 4 + body_shift_x + (arm_angle * 3)
            draw_rect_pixel(skin_draw, hand_x, 14, 3, 3, Colors['skin'])

            front_leg_x = 5 + body_shift_x
            back_leg_x = 7 + body_shift_x

            if frame_idx == 0: 
                 draw_rect_pixel(clothes_draw, front_leg_x, 19, 4, 3, Colors['pants_main'])
                 draw_rect_pixel(clothes_draw, front_leg_x, 22, 4, 2, Colors['outline'])
            elif frame_idx == 1: 
                 draw_rect_pixel(clothes_draw, back_leg_x, 19, 3, 3, Colors['pants_shadow'])
                 draw_rect_pixel(clothes_draw, back_leg_x, 22, 3, 2, Colors['outline'])
                 draw_rect_pixel(clothes_draw, front_leg_x - 2, 18, 3, 3, Colors['pants_main'])
                 draw_rect_pixel(clothes_draw, front_leg_x - 2, 21, 3, 2, Colors['outline'])
            elif frame_idx == 2: 
                 draw_rect_pixel(clothes_draw, front_leg_x, 19, 3, 3, Colors['pants_shadow'])
                 draw_rect_pixel(clothes_draw, front_leg_x, 22, 3, 2, Colors['outline'])
                 draw_rect_pixel(clothes_draw, back_leg_x + 1, 18, 3, 3, Colors['pants_main'])
                 draw_rect_pixel(clothes_draw, back_leg_x + 1, 21, 3, 2, Colors['outline'])

    # --- FRAME COMPOSITION ---

    def composite_frame(self, direction, frame_idx):
        lyr_skin = create_blank_layer()
        lyr_eyes = create_blank_layer()
        lyr_hair = create_blank_layer()
        lyr_clothes = create_blank_layer()

        dr_skin = ImageDraw.Draw(lyr_skin)
        dr_eyes = ImageDraw.Draw(lyr_eyes)
        dr_hair = ImageDraw.Draw(lyr_hair)
        dr_clothes = ImageDraw.Draw(lyr_clothes)

        self.draw_head_base(dr_skin, direction)
        self.draw_eyes(dr_eyes, direction)
        self.draw_hair(dr_hair, direction)
        self.draw_torso_clothes(dr_clothes, direction)
        self.draw_limbs(dr_skin, dr_clothes, direction, frame_idx)

        lyr_skin_outlined = apply_outline(lyr_skin, Colors['outline'])
        lyr_clothes_outlined = apply_outline(lyr_clothes, Colors['outline'])
        lyr_hair_outlined = apply_outline(lyr_hair, Colors['outline'])

        final_comp = Image.new('RGBA', (FRAME_WIDTH, FRAME_HEIGHT), Colors['clear'])
        final_comp = Image.alpha_composite(final_comp, lyr_skin_outlined)
        final_comp = Image.alpha_composite(final_comp, lyr_eyes)
        final_comp = Image.alpha_composite(final_comp, lyr_clothes_outlined)
        final_comp = Image.alpha_composite(final_comp, lyr_hair_outlined)

        return final_comp

    def generate_all(self):
        directions = ['down', 'up', 'left', 'right']
        frames_per_dir = 3 

        print(f"Starting generation. Saving to: {OUTPUT_DIR}")

        # Dictionary to map logic to filenames you requested
        generated_sheets = {}

        for direction in directions:
            draw_dir = direction
            need_flip = False
            if direction == 'right':
                draw_dir = 'left' 
                need_flip = True

            if draw_dir == 'left': draw_dir = 'side'

            frames_list = []
            for f_idx in range(frames_per_dir):
                img = self.composite_frame(draw_dir, f_idx)
                if need_flip:
                    img = ImageOps.mirror(img)
                frames_list.append(img)
            
            # Create the sprite sheet (Strip of 3)
            sheet = Image.new('RGBA', (FRAME_WIDTH * frames_per_dir, FRAME_HEIGHT), Colors['clear'])
            for i, img in enumerate(frames_list):
                sheet.paste(img, (i * FRAME_WIDTH, 0))
            
            # Store the sheet
            filename = f"{direction}sprite.png"
            filepath = os.path.join(OUTPUT_DIR, filename)
            sheet.save(filepath)
            print(f"Generated Sheet: {filepath}")

            # Special case: Save player.png (Standing Down)
            if direction == 'down':
                player_path = os.path.join(OUTPUT_DIR, "player.png")
                frames_list[0].save(player_path)
                print(f"Generated Player: {player_path}")

        print("Generation Complete! 5 images created.")

if __name__ == "__main__":
    generator = PlayerGenerator()
    generator.generate_all()