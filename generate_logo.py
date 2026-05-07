#!/usr/bin/env python3
"""
Generate a carrot syringe logo for the pharmacy system.
This creates both PNG and SVG versions.
"""

from PIL import Image, ImageDraw
import os

def create_carrot_syringe_logo():
    """Create a carrot syringe logo image."""
    # Image size
    size = 256
    img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    
    # Carrot body (orange gradient approximation with filled polygon)
    # Carrot shape - pointed at bottom
    carrot_points = [
        (80, 40),   # top-left
        (176, 40),  # top-right
        (200, 180), # middle-right (widest)
        (128, 220), # bottom point (center)
        (56, 180),  # middle-left (widest)
    ]
    
    # Draw carrot body
    draw.polygon(carrot_points, fill=(255, 127, 39, 255), outline=(230, 100, 20, 255))
    
    # Draw carrot highlight (lighter stripe on left)
    highlight_points = [
        (95, 50),
        (140, 50),
        (160, 150),
        (120, 150),
    ]
    draw.polygon(highlight_points, fill=(255, 180, 100, 200))
    
    # Carrot leaves (green)
    # Left leaf
    left_leaf = [
        (90, 35),
        (75, 15),
        (85, 40),
    ]
    draw.polygon(left_leaf, fill=(34, 197, 94, 255))
    
    # Center leaf
    center_leaf = [
        (128, 25),
        (128, 5),
        (135, 35),
    ]
    draw.polygon(center_leaf, fill=(34, 197, 94, 255))
    
    # Right leaf
    right_leaf = [
        (166, 35),
        (181, 15),
        (171, 40),
    ]
    draw.polygon(right_leaf, fill=(34, 197, 94, 255))
    
    # Syringe needle (white and red)
    # Syringe barrel (white cylinder)
    barrel_rect = [140, 100, 220, 140]
    draw.rectangle(barrel_rect, fill=(240, 240, 240, 255), outline=(200, 200, 200, 255))
    
    # Syringe plunger (red)
    plunger_rect = [180, 110, 210, 130]
    draw.rectangle(plunger_rect, fill=(239, 68, 68, 255), outline=(220, 30, 30, 255))
    
    # Syringe needle (thin, at angle)
    # Needle going into carrot
    needle_start = (220, 120)
    needle_end = (240, 110)
    draw.line([needle_start, needle_end], fill=(200, 200, 200, 255), width=3)
    
    # Needle tip (slightly darker)
    needle_tip = (242, 108)
    draw.ellipse([needle_tip[0]-2, needle_tip[1]-2, needle_tip[0]+2, needle_tip[1]+2], 
                 fill=(180, 180, 180, 255))
    
    return img

def main():
    """Generate and save the logo."""
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = script_dir  # Assuming we run from project root
    
    img = create_carrot_syringe_logo()
    
    # Save as PNG
    png_path = os.path.join(project_root, 'carrot_syringe_logo.png')
    img.save(png_path, 'PNG')
    print(f"✓ Created carrot_syringe_logo.png")
    
    # Also save in build directory if it exists
    build_dir = os.path.join(project_root, 'build')
    if os.path.isdir(build_dir):
        build_png_path = os.path.join(build_dir, 'carrot_syringe_logo.png')
        img.save(build_png_path, 'PNG')
        print(f"✓ Copied to build/carrot_syringe_logo.png")

if __name__ == '__main__':
    main()
