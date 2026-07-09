from __future__ import annotations

import re
import shutil
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile


ROOT = Path(__file__).resolve().parent
SRC = ROOT / "paper_output" / "基于XMC7100的仓储巡视小车与多源传感融合报警系统_作品报告.docx"
DST = ROOT / "paper_output" / "基于XMC7100的仓储巡视小车与多源传感融合报警系统_作品报告_去空格版.docx"

CJK = r"\u3400-\u4DBF\u4E00-\u9FFF\uF900-\uFAFF"
LATIN_DIGIT = r"A-Za-z0-9"


def normalize_text_spacing(xml_text: str) -> str:
    previous = None
    current = xml_text
    while previous != current:
        previous = current
        current = re.sub(fr"([{LATIN_DIGIT}]) ([{CJK}])", r"\1\2", current)
        current = re.sub(fr"([{CJK}]) ([{LATIN_DIGIT}])", r"\1\2", current)
    return current


def normalize_docx(src: Path, dst: Path) -> None:
    tmp = dst.with_suffix(".tmp.docx")
    with ZipFile(src, "r") as zin, ZipFile(tmp, "w", ZIP_DEFLATED) as zout:
        for item in zin.infolist():
            data = zin.read(item.filename)
            if item.filename.startswith("word/") and item.filename.endswith(".xml"):
                try:
                    text = data.decode("utf-8")
                except UnicodeDecodeError:
                    zout.writestr(item, data)
                    continue
                data = normalize_text_spacing(text).encode("utf-8")
            zout.writestr(item, data)
    shutil.move(str(tmp), str(dst))


if __name__ == "__main__":
    normalize_docx(SRC, DST)
    print(DST)
