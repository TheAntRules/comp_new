import base64

input_file = "output.png"
output_file = "logo_base64.txt"

with open(input_file, "rb") as f:
    encoded = base64.b64encode(f.read()).decode("utf-8")

with open(output_file, "w") as f:
    f.write(f"data:image/png;base64,{encoded}")

print(f"Base64 data saved to {output_file}")
print(f"Length: {len(encoded):,} characters")
