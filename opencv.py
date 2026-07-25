import cv2
import numpy as np

input_path = "input.png"
output_path = "output.png"

# Load image
img = cv2.imread(input_path, cv2.IMREAD_COLOR)
if img is None:
    raise FileNotFoundError(f"Could not read {input_path}")

# Work in float for smoother compositing
img_f = img.astype(np.float32) / 255.0

# Background color: BGR = (30, 30, 30)
bg = np.array([30, 30, 30], dtype=np.float32) / 255.0

# Detect dark, low-saturation pixels (the black text/logo parts)
# Convert to HSV for robust "is this black/gray?" detection
hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV).astype(np.float32)
h, s, v = cv2.split(hsv)

# Mask for black/gray text regions.
# Tune these thresholds if needed for your image.
dark_mask = (v < 180) & (s < 60)

# Turn the dark pixels into an alpha-like coverage map:
# 1.0 = fully text, 0.0 = fully background
# This preserves anti-aliasing at edges.
coverage = np.clip((180.0 - v) / 180.0, 0.0, 1.0)
coverage = np.where(dark_mask, coverage, 0.0).astype(np.float32)

# Optional: slightly smooth the mask to avoid speckling, while keeping edges clean
coverage_blur = cv2.GaussianBlur(coverage, (0, 0), 0.6)

# Replace dark text with white, composited over dark background
white = np.array([1.0, 1.0, 1.0], dtype=np.float32)
out = img_f.copy()

# For the black parts, render as white on dark background
for c in range(3):
    out[..., c] = out[..., c] * (1.0 - coverage_blur) + white[c] * coverage_blur

# Put the whole image onto the dark background where the original was white
# (This helps the image read correctly on dark mode sites.)
# Use a "non-white" mask based on brightness to preserve colored logo parts.
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY).astype(np.float32) / 255.0
nonwhite = np.clip((0.98 - gray) / 0.98, 0.0, 1.0).astype(np.float32)
nonwhite = cv2.GaussianBlur(nonwhite, (0, 0), 0.4)

for c in range(3):
    out[..., c] = out[..., c] * nonwhite + bg[c] * (1.0 - nonwhite)

# Convert back to uint8 and save
out = np.clip(out * 255.0, 0, 255).astype(np.uint8)
cv2.imwrite(output_path, out)

print(f"Saved: {output_path}")
