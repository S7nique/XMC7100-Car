from __future__ import annotations

import re
import xml.etree.ElementTree as ET
from pathlib import Path
from zipfile import ZipFile

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH


P = Path("paper_output/report_center_indent_xiaosi.docx")


def main() -> None:
    d = Document(str(P))
    heading_total = 0
    heading_center = 0
    body_total = 0
    body_indent = 0
    body_size_ok = 0
    caption_total = 0
    caption_center = 0

    for para in d.paragraphs:
        txt = para.text.strip()
        if not txt:
            continue
        if para.style.name.startswith("Heading"):
            heading_total += 1
            centered = (
                para.alignment == WD_ALIGN_PARAGRAPH.CENTER
                or para.style.paragraph_format.alignment == WD_ALIGN_PARAGRAPH.CENTER
            )
            heading_center += int(centered)
        elif (
            para.style.name == "Normal"
            and not txt.startswith("图")
            and not txt.startswith("（")
            and not txt.startswith("基于XMC7100")
        ):
            body_total += 1
            indent = para.paragraph_format.first_line_indent
            body_indent += int(indent is not None and abs(indent.pt - 24) < 0.5)
            runs = [r for r in para.runs if r.text.strip()]
            body_size_ok += int(
                not runs or all(r.font.size is None or abs(r.font.size.pt - 12) < 0.5 for r in runs)
            )
        if txt.startswith("图"):
            caption_total += 1
            caption_center += int(para.alignment == WD_ALIGN_PARAGRAPH.CENTER)

    print("headings_center", heading_center, "/", heading_total)
    print("body_indent", body_indent, "/", body_total)
    print("body_size_ok", body_size_ok, "/", body_total)
    print("captions_center", caption_center, "/", caption_total)

    with ZipFile(P) as z:
        docxml = z.read("word/document.xml").decode("utf-8")
        print("refs", len(re.findall(r"<w:t>\[\d+\]", docxml)))
        print("title", "基于XMC7100的仓储巡视小车与多源传感融合报警系统" in docxml)
        ns = {
            "a": "http://schemas.openxmlformats.org/drawingml/2006/main",
            "w": "http://schemas.openxmlformats.org/wordprocessingml/2006/main",
        }
        headers = [n for n in z.namelist() if n.startswith("word/header") and n.endswith(".xml")]
        for h in headers:
            root = ET.fromstring(z.read(h))
            has_image = root.find(".//a:blip", ns) is not None
            text_len = len("".join(t.text or "" for t in root.findall(".//w:t", ns)))
            print(h, "has_image", has_image, "text_len", text_len)


if __name__ == "__main__":
    main()
