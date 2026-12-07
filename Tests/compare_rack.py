import argparse
from PIL import Image, ImageChops, ImageStat
p=argparse.ArgumentParser()
p.add_argument("reference");p.add_argument("candidate");p.add_argument("--diff",default="rack-difference.png")
a=p.parse_args()
ref=Image.open(a.reference).convert("RGB")
candidate=Image.open(a.candidate).convert("RGB")
if candidate.size!=ref.size:
    raise SystemExit(f"Dimension mismatch: reference={ref.size}, candidate={candidate.size}; use matching capture")
diff=ImageChops.difference(ref,candidate)
diff.save(a.diff)
mae=sum(ImageStat.Stat(diff).mean)/3
print(f"RGB mean absolute error: {mae:.3f}/255; lower is closer")
print("Visual inspection remains required; animation phase and fonts may affect pixel differences.")
