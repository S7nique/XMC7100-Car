from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn
from docx.shared import Pt


ROOT = Path(__file__).resolve().parent
SRC = ROOT / "paper_output" / "format_source.docx"
DST = ROOT / "paper_output" / "report_center_indent_xiaosi.docx"


def set_run_font(run, size_pt: float = 12.0) -> None:
    run.font.size = Pt(size_pt)
    run.font.name = "宋体"
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.rFonts
    if rfonts is None:
        rfonts = rpr._add_rFonts()
    rfonts.set(qn("w:eastAsia"), "宋体")
    rfonts.set(qn("w:ascii"), "Times New Roman")
    rfonts.set(qn("w:hAnsi"), "Times New Roman")


def is_heading(paragraph) -> bool:
    return paragraph.style is not None and paragraph.style.name.startswith("Heading")


def is_caption_text(text: str) -> bool:
    return text.startswith("图") and any(ch.isdigit() for ch in text[:4])


def is_main_title(text: str) -> bool:
    return text.startswith("基于XMC7100的仓储巡视小车")


def is_note_under_title(text: str) -> bool:
    return text.startswith("（") and text.endswith("）")


def format_paragraph(paragraph, in_table: bool = False) -> None:
    text = paragraph.text.strip()
    heading = is_heading(paragraph)
    caption = is_caption_text(text)
    main_title = is_main_title(text)
    note_title = is_note_under_title(text)

    if heading or caption or main_title or note_title:
        paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
        paragraph.paragraph_format.first_line_indent = Pt(0)
    elif text and not in_table and paragraph.style is not None and paragraph.style.name == "Normal":
        paragraph.paragraph_format.first_line_indent = Pt(24)

    if not heading and text:
        for run in paragraph.runs:
            set_run_font(run, 12.0)


def safe_set_style_font(style) -> None:
    style.font.size = Pt(12)
    style.font.name = "宋体"
    rpr = style._element.get_or_add_rPr()
    rfonts = rpr.rFonts
    if rfonts is None:
        rfonts = rpr._add_rFonts()
    rfonts.set(qn("w:eastAsia"), "宋体")
    rfonts.set(qn("w:ascii"), "Times New Roman")
    rfonts.set(qn("w:hAnsi"), "Times New Roman")


def format_docx(src: Path, dst: Path) -> None:
    doc = Document(str(src))

    for style_name in ("Normal", "List Paragraph"):
        if style_name in doc.styles:
            safe_set_style_font(doc.styles[style_name])

    for style_name in ("Heading 1", "Heading 2", "Heading 3"):
        if style_name in doc.styles:
            doc.styles[style_name].paragraph_format.alignment = WD_ALIGN_PARAGRAPH.CENTER

    for paragraph in doc.paragraphs:
        format_paragraph(paragraph)

    for table in doc.tables:
        for row in table.rows:
            for cell in row.cells:
                for paragraph in cell.paragraphs:
                    format_paragraph(paragraph, in_table=True)

    doc.save(str(dst))


if __name__ == "__main__":
    format_docx(SRC, DST)
    print(DST)
