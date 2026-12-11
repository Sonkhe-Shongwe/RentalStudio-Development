#!/usr/bin/env python3
"""Render pinned fictional design SVGs using local Chromium, not a native Qt run."""
import base64
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
from PIL import Image
from playwright.sync_api import sync_playwright

HERE = Path(__file__).resolve().parent
OUT = Path(os.environ.get("VISUAL_OUT", "/tmp/rentinmotion-flagship-render")).resolve()
NAMES = ("obsidian", "precision", "atelier", "flagships")
subprocess.run(["node", str(HERE / "rebuild.mjs")], check=True)
board = HERE / "generated" / "flagships.svg"
if board.read_bytes() != (HERE / "flagships.svg").read_bytes():
    raise SystemExit("Archived board differs from rebuilt board")
OUT.mkdir(parents=True, exist_ok=True)
browser_path = os.environ.get("CHROME_PATH") or shutil.which("google-chrome") or shutil.which("chromium")
if not browser_path:
    raise SystemExit("System Chrome/Chromium is required; no browser download")
report = {"source": subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip(), "board_exact": True, "frames": []}
with sync_playwright() as p:
    browser = p.chromium.launch(executable_path=browser_path, args=["--no-sandbox", "--disable-gpu"])
    report["browser"] = browser.version
    for name in NAMES:
        width, height = 1500, 2636 if name == "flagships" else 860
        svg = (HERE / "generated" / (name + ".svg")).read_text(encoding="utf-8")
        page = browser.new_page(viewport={"width": width, "height": height}, device_scale_factor=1)
        page.route("**/*", lambda route: route.abort())
        page.set_content("<!doctype html><html><body style='margin:0;overflow:hidden'>" + svg + "</body></html>")
        page.evaluate("document.fonts.ready")
        result = page.evaluate("""() => {
          const root = document.querySelector('svg');
          const bounds = root.getBoundingClientRect();
          const texts = Array.from(root.querySelectorAll('text'), n => {
            const b=n.getBoundingClientRect();
            return {text:n.textContent,x:b.x,y:b.y,r:b.right,b:b.bottom};
          });
          const outside = texts.filter(t=>t.x<-.5||t.y<-.5||t.r>bounds.width+.5||t.b>bounds.height+.5);
          const overlaps=[];
          for(let i=0;i<texts.length;i++) for(let j=i+1;j<texts.length;j++){
            const a=texts[i],b=texts[j];
            const w=Math.min(a.r,b.r)-Math.max(a.x,b.x),h=Math.min(a.b,b.b)-Math.max(a.y,b.y);
            if(w>2&&h>2) overlaps.push({a:a.text,b:b.text,w:Math.round(w),h:Math.round(h)});
          }
          return {width:bounds.width,height:bounds.height,text_count:texts.length,outside,overlaps};
        }""")
        png = OUT / (name + ".png")
        page.screenshot(path=str(png), animations="disabled")
        page.close()
        with Image.open(png) as image:
            if image.size != (width,height) or result["width"] != width or result["height"] != height:
                raise SystemExit("Unexpected viewport: "+name)
            colors=image.convert("RGB").resize((150,86)).getcolors(150*86)
            if colors is None or len(colors)<20:
                raise SystemExit("Blank or suspicious render: "+name)
            if name != "flagships":
                preview=OUT / (name + "-preview.jpg")
                image.convert("RGB").resize((1050,602),Image.Resampling.LANCZOS).save(preview,quality=82,optimize=True)
                encoded=base64.b64encode(preview.read_bytes()).decode("ascii")
                pieces=[encoded[i:i+4096] for i in range(0,len(encoded),4096)]
                for i,piece in enumerate(pieces):
                    print(f"VISUAL_PREVIEW {name} {i+1}/{len(pieces)} {piece}",flush=True)
                result["preview_sha256"]=hashlib.sha256(preview.read_bytes()).hexdigest()
        result.update(name=name,png_sha256=hashlib.sha256(png.read_bytes()).hexdigest(),png_bytes=png.stat().st_size)
        report["frames"].append(result)
    browser.close()
(OUT / "report.json").write_text(json.dumps(report,indent=2)+"\n")
print("VISUAL_REPORT "+json.dumps(report,separators=(",",":")),flush=True)
# Overlap and viewport findings are evidence, not blanket visual acceptance.
if any(f["outside"] or f["overlaps"] for f in report["frames"]):
    raise SystemExit("Text outside viewport or glyph bounds overlap; inspect rendered evidence")
