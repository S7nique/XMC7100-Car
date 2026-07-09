from __future__ import annotations

from pathlib import Path
from typing import Iterable
from zipfile import ZipFile, ZIP_DEFLATED

from PIL import Image, ImageDraw, ImageFont
from docx import Document
from docx.enum.table import WD_ALIGN_VERTICAL, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Inches, Pt, RGBColor
from docx.enum.style import WD_STYLE_TYPE


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "paper_output"
FIG = OUT / "figures"
OUT.mkdir(exist_ok=True)
FIG.mkdir(exist_ok=True)

TEMPLATE = ROOT / "contest_template.docx"
DOCX_OUT = OUT / "XMC7100_RDKX3_智能小车作品报告.docx"

TITLE = "基于 XMC7100 与 RDK X3 的 ROS2 智能差速移动机器人控制系统"


def font_path() -> str:
    candidates = [
        r"C:\Windows\Fonts\msyh.ttc",
        r"C:\Windows\Fonts\simsun.ttc",
        r"C:\Windows\Fonts\simhei.ttf",
        r"C:\Windows\Fonts\arial.ttf",
    ]
    for item in candidates:
        if Path(item).exists():
            return item
    return ""


FONT_PATH = font_path()


def get_font(size: int, bold: bool = False) -> ImageFont.FreeTypeFont:
    if FONT_PATH:
        return ImageFont.truetype(FONT_PATH, size)
    return ImageFont.load_default()


def wrap_text(draw: ImageDraw.ImageDraw, text: str, font: ImageFont.ImageFont, max_width: int) -> list[str]:
    lines: list[str] = []
    for para in text.split("\n"):
        line = ""
        for ch in para:
            test = line + ch
            if draw.textbbox((0, 0), test, font=font)[2] <= max_width:
                line = test
            else:
                if line:
                    lines.append(line)
                line = ch
        if line:
            lines.append(line)
    return lines or [""]


def draw_box(
    draw: ImageDraw.ImageDraw,
    xy: tuple[int, int, int, int],
    text: str,
    fill: str = "#F7FAFC",
    outline: str = "#2B6CB0",
    font_size: int = 26,
) -> None:
    x1, y1, x2, y2 = xy
    draw.rounded_rectangle(xy, radius=16, fill=fill, outline=outline, width=3)
    font = get_font(font_size)
    lines = wrap_text(draw, text, font, x2 - x1 - 28)
    line_h = font_size + 8
    total_h = len(lines) * line_h
    y = y1 + ((y2 - y1) - total_h) // 2
    for line in lines:
        w = draw.textbbox((0, 0), line, font=font)[2]
        draw.text((x1 + (x2 - x1 - w) // 2, y), line, fill="#1A202C", font=font)
        y += line_h


def draw_arrow(draw: ImageDraw.ImageDraw, start: tuple[int, int], end: tuple[int, int], color: str = "#2D3748") -> None:
    draw.line((start, end), fill=color, width=4)
    sx, sy = start
    ex, ey = end
    if abs(ex - sx) >= abs(ey - sy):
        direction = 1 if ex > sx else -1
        pts = [(ex, ey), (ex - 16 * direction, ey - 9), (ex - 16 * direction, ey + 9)]
    else:
        direction = 1 if ey > sy else -1
        pts = [(ex, ey), (ex - 9, ey - 16 * direction), (ex + 9, ey - 16 * direction)]
    draw.polygon(pts, fill=color)


def save_png(img: Image.Image, name: str) -> Path:
    path = FIG / name
    img.save(path, "PNG")
    return path


def make_figures() -> dict[str, Path]:
    figs: dict[str, Path] = {}
    title_font = get_font(34)
    small_font = get_font(22)

    img = Image.new("RGB", (1600, 900), "white")
    d = ImageDraw.Draw(img)
    d.text((50, 32), "系统总体架构", fill="#111827", font=title_font)
    boxes = {
        "phone": (70, 170, 360, 300, "手机/浏览器\nHTTP 控制页面"),
        "rdk": (440, 115, 860, 355, "RDK X3 上位机\nROS2 / Nav2\nCartographer\n网页遥控与 /cmd_vel"),
        "xmc": (990, 115, 1360, 355, "XMC7100 下位机\nUART 协议解析\nPID 电机闭环"),
        "motor": (1010, 515, 1450, 685, "差速底盘执行层\nPWM 驱动 / 编码器反馈"),
        "sensor": (440, 525, 860, 705, "环境与状态感知\n雷达 / 相机 / IMU / 里程计"),
    }
    for _, (x1, y1, x2, y2, txt) in boxes.items():
        draw_box(d, (x1, y1, x2, y2), txt)
    draw_arrow(d, (360, 235), (440, 235))
    draw_arrow(d, (860, 235), (990, 235))
    draw_arrow(d, (1175, 355), (1175, 515))
    draw_arrow(d, (1010, 600), (860, 615))
    draw_arrow(d, (650, 525), (650, 355))
    d.text((374, 198), "HTTP/API", fill="#374151", font=small_font)
    d.text((875, 270), "UART 115200, 0x55...0xBB", fill="#374151", font=small_font)
    d.text((872, 632), "/odom /imu /tf", fill="#374151", font=small_font)
    figs["architecture"] = save_png(img, "fig01_architecture.png")

    img = Image.new("RGB", (1900, 620), "white")
    d = ImageDraw.Draw(img)
    d.text((50, 34), "UART 通信帧结构", fill="#111827", font=title_font)
    labels = [
        ("帧头\n0x55", 180),
        ("功能码\nfunc_id", 220),
        ("长度\npayload_len", 260),
        ("载荷\npayload...", 440),
        ("校验\nsum(payload)&0xFF", 310),
        ("帧尾\n0xBB", 180),
    ]
    x = 90
    y1, y2 = 210, 360
    colors = ["#DBEAFE", "#E0E7FF", "#EDE9FE", "#DCFCE7", "#FEF3C7", "#FEE2E2"]
    for i, (label, w) in enumerate(labels):
        draw_box(d, (x, y1, x + w, y2), label, fill=colors[i], outline="#4B5563", font_size=24)
        x += w + 12
    d.text((90, 430), "上位机到下位机：0x01 轮速命令；下位机到上位机：0x02 轮速反馈、0x03 加速度、0x04 陀螺仪、0x05 角度占位、0x06 状态。", fill="#1F2937", font=small_font)
    d.text((90, 475), "轮速载荷：left_dir, left_l, left_h, right_dir, right_l, right_h；方向字节 0x00 表示反向，非零表示正向。", fill="#1F2937", font=small_font)
    figs["protocol"] = save_png(img, "fig02_protocol.png")

    img = Image.new("RGB", (1600, 1050), "white")
    d = ImageDraw.Draw(img)
    d.text((50, 32), "XMC7100 固件主流程", fill="#111827", font=title_font)
    flow = [
        (620, 100, 980, 190, "OriginBot_Platform_Init\n外设、PWM、编码器、I2C、UART"),
        (620, 250, 980, 340, "PID_Init\n左右轮 PID 参数初始化"),
        (620, 400, 980, 490, "SysTick 10 ms\n产生周期控制标志"),
        (250, 610, 610, 730, "接收上位机命令\nUpper_Data_Receive\nParse_Cmd_Data"),
        (620, 610, 980, 730, "Motion_Control_10ms\n编码器测速 + PID + PWM"),
        (990, 610, 1350, 730, "40 ms 状态上报\n轮速 / IMU / 状态帧"),
        (620, 850, 980, 940, "异常处理\n串口错误触发急停与缓存清理"),
    ]
    for x1, y1, x2, y2, txt in flow:
        draw_box(d, (x1, y1, x2, y2), txt, fill="#F8FAFC", outline="#2563EB", font_size=24)
    draw_arrow(d, (800, 190), (800, 250))
    draw_arrow(d, (800, 340), (800, 400))
    draw_arrow(d, (800, 490), (430, 610))
    draw_arrow(d, (800, 490), (800, 610))
    draw_arrow(d, (800, 490), (1170, 610))
    draw_arrow(d, (800, 730), (800, 850))
    d.text((190, 770), "命令帧：运动、LED/蜂鸣器、左右 PID 参数", fill="#374151", font=small_font)
    d.text((1030, 770), "反馈帧：轮速、加速度、角速度、状态", fill="#374151", font=small_font)
    figs["firmware"] = save_png(img, "fig03_firmware_flow.png")

    img = Image.new("RGB", (1600, 920), "white")
    d = ImageDraw.Draw(img)
    d.text((50, 32), "RDK X3 ROS2 数据流", fill="#111827", font=title_font)
    boxes = [
        (80, 150, 360, 260, "网页遥控\nHTTP 8000"),
        (80, 370, 360, 480, "Nav2 / 手柄\n/cmd_vel"),
        (500, 240, 850, 400, "xmc7100_base_odom_bridge\nTwist -> UART\nUART -> Odom/IMU"),
        (980, 130, 1300, 260, "XMC7100\n轮速控制与反馈"),
        (980, 360, 1300, 490, "/odom /imu /tf\n25 Hz 发布"),
        (500, 570, 850, 710, "激光雷达 / 相机\n/scan /image_raw"),
        (980, 590, 1300, 720, "SLAM / 导航\n/map / path / goal"),
    ]
    for b in boxes:
        draw_box(d, b[:4], b[4], fill="#F7FAFC", outline="#0F766E", font_size=24)
    draw_arrow(d, (360, 205), (500, 285))
    draw_arrow(d, (360, 425), (500, 355))
    draw_arrow(d, (850, 320), (980, 195))
    draw_arrow(d, (980, 425), (850, 355))
    draw_arrow(d, (850, 640), (980, 655))
    draw_arrow(d, (1140, 590), (1140, 490))
    d.text((888, 292), "UART /dev/ttyS3", fill="#374151", font=small_font)
    d.text((910, 405), "反馈解析", fill="#374151", font=small_font)
    figs["rdk_flow"] = save_png(img, "fig04_rdk_ros_flow.png")

    img = Image.new("RGB", (1600, 880), "white")
    d = ImageDraw.Draw(img)
    d.text((50, 32), "建图与导航运行流程", fill="#111827", font=title_font)
    steps = [
        (80, 180, 330, 290, "1. 加载 ROS 环境\nros_env.sh"),
        (410, 180, 660, 290, "2. 启动底盘桥\nrun_base.sh"),
        (740, 180, 990, 290, "3. 启动雷达\nrun_lidar.sh"),
        (1070, 180, 1320, 290, "4. SLAM 建图\nrun_slam.sh"),
        (1070, 470, 1320, 580, "5. 保存地图\nsave_map.sh"),
        (740, 470, 990, 580, "6. 启动导航\nrun_nav.sh"),
        (410, 470, 660, 580, "7. 设置初始位姿\nset_initial_pose.sh"),
        (80, 470, 330, 580, "8. 目标点导航\nNav2 规划控制"),
    ]
    for b in steps:
        draw_box(d, b[:4], b[4], fill="#FFF7ED", outline="#EA580C", font_size=23)
    for a, b in zip(steps[:4], steps[1:4]):
        draw_arrow(d, ((a[2]), (a[1] + a[3]) // 2), (b[0], (b[1] + b[3]) // 2), "#9A3412")
    draw_arrow(d, (1195, 290), (1195, 470), "#9A3412")
    for a, b in zip(steps[4:], steps[5:]):
        draw_arrow(d, (a[0], (a[1] + a[3]) // 2), (b[2], (b[1] + b[3]) // 2), "#9A3412")
    d.text((100, 690), "预期主题：/cmd_vel、/odom、/imu、/scan、/tf、/map；预期 TF 链：map -> odom -> base_footprint/base_link -> laser_link。", fill="#1F2937", font=small_font)
    figs["bringup"] = save_png(img, "fig05_bringup_flow.png")

    return figs


def clear_body(doc: Document) -> None:
    body = doc._body._element
    for child in list(body):
        if child.tag.endswith("sectPr"):
            continue
        body.remove(child)


def set_east_asian_font(run, font_name: str) -> None:
    run.font.name = font_name
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.rFonts
    if rfonts is None:
        rfonts = OxmlElement("w:rFonts")
        rpr.append(rfonts)
    rfonts.set(qn("w:eastAsia"), font_name)
    rfonts.set(qn("w:ascii"), "Times New Roman")
    rfonts.set(qn("w:hAnsi"), "Times New Roman")


def set_doc_styles(doc: Document) -> None:
    normal = doc.styles["Normal"]
    normal.font.name = "Times New Roman"
    normal._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")
    normal.font.size = Pt(11)
    normal.paragraph_format.line_spacing = 1.25
    normal.paragraph_format.space_after = Pt(6)

    for style_name, size, color, before, after, font in [
        ("Heading 1", 16, RGBColor(0x1F, 0x4E, 0x79), 14, 8, "黑体"),
        ("Heading 2", 14, RGBColor(0x2F, 0x55, 0x97), 10, 6, "黑体"),
        ("Heading 3", 12, RGBColor(0x1F, 0x4E, 0x79), 8, 4, "黑体"),
    ]:
        try:
            st = doc.styles[style_name]
        except KeyError:
            st = doc.styles.add_style(style_name, WD_STYLE_TYPE.PARAGRAPH)
        st.font.name = "Times New Roman"
        st._element.rPr.rFonts.set(qn("w:eastAsia"), font)
        st.font.size = Pt(size)
        st.font.bold = True
        st.font.color.rgb = color
        st.paragraph_format.space_before = Pt(before)
        st.paragraph_format.space_after = Pt(after)
        st.paragraph_format.keep_with_next = True


def add_page_number(paragraph) -> None:
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = paragraph.add_run("第 ")
    fld_begin = OxmlElement("w:fldChar")
    fld_begin.set(qn("w:fldCharType"), "begin")
    instr = OxmlElement("w:instrText")
    instr.set(qn("xml:space"), "preserve")
    instr.text = "PAGE"
    fld_end = OxmlElement("w:fldChar")
    fld_end.set(qn("w:fldCharType"), "end")
    run._r.append(fld_begin)
    run._r.append(instr)
    run._r.append(fld_end)
    paragraph.add_run(" 页")


def add_p(doc: Document, text: str = "", style: str | None = None, align=None, bold: bool = False) -> None:
    p = doc.add_paragraph(style=style)
    if align is not None:
        p.alignment = align
    run = p.add_run(text)
    set_east_asian_font(run, "宋体")
    run.bold = bold
    return p


def add_heading(doc: Document, text: str, level: int = 1) -> None:
    p = doc.add_heading(text, level=level)
    for run in p.runs:
        set_east_asian_font(run, "黑体")


def add_bullets(doc: Document, items: Iterable[str]) -> None:
    for item in items:
        p = doc.add_paragraph(style="List Paragraph")
        run = p.add_run(f"（{len([x for x in p._parent._element])}）{item}" if False else f"• {item}")
        set_east_asian_font(run, "宋体")


def add_numbered(doc: Document, items: Iterable[str]) -> None:
    for idx, item in enumerate(items, 1):
        p = doc.add_paragraph(style="List Paragraph")
        run = p.add_run(f"{idx}. {item}")
        set_east_asian_font(run, "宋体")


def add_caption(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    set_east_asian_font(run, "宋体")
    run.font.size = Pt(10)
    run.font.color.rgb = RGBColor(0x4B, 0x55, 0x63)


def shade_cell(cell, fill: str) -> None:
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = tc_pr.find(qn("w:shd"))
    if shd is None:
        shd = OxmlElement("w:shd")
        tc_pr.append(shd)
    shd.set(qn("w:fill"), fill)


def set_cell_text(cell, text: str, bold: bool = False) -> None:
    cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
    cell.text = ""
    p = cell.paragraphs[0]
    p.paragraph_format.space_after = Pt(0)
    run = p.add_run(text)
    set_east_asian_font(run, "宋体")
    run.font.size = Pt(10)
    run.bold = bold


def set_table_borders(table) -> None:
    tbl_pr = table._tbl.tblPr
    borders = tbl_pr.find(qn("w:tblBorders"))
    if borders is None:
        borders = OxmlElement("w:tblBorders")
        tbl_pr.append(borders)
    for edge in ["top", "left", "bottom", "right", "insideH", "insideV"]:
        tag = qn(f"w:{edge}")
        element = borders.find(tag)
        if element is None:
            element = OxmlElement(f"w:{edge}")
            borders.append(element)
        element.set(qn("w:val"), "single")
        element.set(qn("w:sz"), "6")
        element.set(qn("w:space"), "0")
        element.set(qn("w:color"), "B7C2D0")


def add_table(doc: Document, headers: list[str], rows: list[list[str]], widths: list[float] | None = None) -> None:
    table = doc.add_table(rows=1, cols=len(headers))
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    set_table_borders(table)
    for i, h in enumerate(headers):
        shade_cell(table.rows[0].cells[i], "E8EEF5")
        set_cell_text(table.rows[0].cells[i], h, bold=True)
    for row in rows:
        cells = table.add_row().cells
        for i, val in enumerate(row):
            set_cell_text(cells[i], val)
    if widths:
        for row in table.rows:
            for i, width in enumerate(widths):
                row.cells[i].width = Inches(width)
    doc.add_paragraph()


def add_placeholder(doc: Document, title: str, detail: str) -> None:
    table = doc.add_table(rows=1, cols=1)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    cell = table.cell(0, 0)
    shade_cell(cell, "FFF2CC")
    cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
    p = cell.paragraphs[0]
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p.paragraph_format.space_before = Pt(10)
    p.paragraph_format.space_after = Pt(10)
    r = p.add_run(f"【请补充图片】{title}\n{detail}")
    set_east_asian_font(r, "黑体")
    r.font.size = Pt(11)
    r.font.color.rgb = RGBColor(0x7A, 0x5A, 0x00)
    doc.add_paragraph()


def add_image(doc: Document, path: Path, caption: str, width: float = 6.2) -> None:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p.add_run().add_picture(str(path), width=Inches(width))
    add_caption(doc, caption)


def add_references(doc: Document) -> None:
    refs = [
        "OriginBot. OriginBot 官方网站与开放资料[EB/OL]. https://www.originbot.org/，访问日期：2026-07-08.",
        "PS-Micro. infineon_xmc7100_carrier_board 开源硬件资料[EB/OL]. https://gitee.com/ps-micro/infineon_xmc7100_carrier_board，访问日期：2026-07-08.",
        "Infineon Technologies. XMC7000 MCU GPIO pins code example and ModusToolbox documentation[EB/OL]. https://github.com/Infineon/mtb-example-pdl-xmc7000-gpio-pins，访问日期：2026-07-08.",
        "Open Robotics. ROS 2 Documentation: Concepts and Tutorials[EB/OL]. https://docs.ros.org/，访问日期：2026-07-08.",
        "Open Robotics. Navigation2 Documentation[EB/OL]. https://navigation.ros.org/，访问日期：2026-07-08.",
    ]
    for i, ref in enumerate(refs, 1):
        p = doc.add_paragraph()
        p.paragraph_format.first_line_indent = Cm(-0.65)
        p.paragraph_format.left_indent = Cm(0.65)
        run = p.add_run(f"[{i}] {ref}")
        set_east_asian_font(run, "宋体")
        run.font.size = Pt(10.5)


def copy_template_image_headers(target_docx: Path) -> None:
    """Reuse the contest template's image header on every page header type."""
    tmp_docx = target_docx.with_suffix(".tmp.docx")
    header_xml = ""
    header_rels = ""
    header_image = b""
    with ZipFile(TEMPLATE, "r") as src:
        header_xml = src.read("word/header2.xml").decode("utf-8")
        header_rels = src.read("word/_rels/header2.xml.rels").decode("utf-8")
        header_image = src.read("word/media/image1.png")

    replace_map = {
        "word/header1.xml": header_xml,
        "word/header2.xml": header_xml,
        "word/header3.xml": header_xml,
        "word/_rels/header1.xml.rels": header_rels,
        "word/_rels/header2.xml.rels": header_rels,
        "word/_rels/header3.xml.rels": header_rels,
        "word/media/image1.png": header_image,
    }
    written = set()
    with ZipFile(target_docx, "r") as zin, ZipFile(tmp_docx, "w", ZIP_DEFLATED) as zout:
        for item in zin.infolist():
            data = zin.read(item.filename)
            if item.filename in replace_map:
                value = replace_map[item.filename]
                data = value.encode("utf-8") if isinstance(value, str) else value
                written.add(item.filename)
            zout.writestr(item, data)
        for filename, value in replace_map.items():
            if filename not in written:
                data = value.encode("utf-8") if isinstance(value, str) else value
                zout.writestr(filename, data)
    tmp_docx.replace(target_docx)


def build_doc() -> None:
    figs = make_figures()
    doc = Document(str(TEMPLATE))
    clear_body(doc)
    set_doc_styles(doc)

    section = doc.sections[0]
    section.page_width = Cm(21)
    section.page_height = Cm(29.7)
    section.top_margin = Cm(2.5)
    section.bottom_margin = Cm(2.5)
    section.left_margin = Cm(2.6)
    section.right_margin = Cm(2.6)
    section.header_distance = Cm(1.5)
    section.footer_distance = Cm(1.5)

    footer = section.footer.paragraphs[0]
    footer.text = ""
    add_page_number(footer)

    add_heading(doc, "作品名称", 2)
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r = p.add_run(TITLE)
    set_east_asian_font(r, "黑体")
    r.font.size = Pt(18)
    r.bold = True

    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r = p.add_run("（本文不包含学校名称、指导教师等信息）")
    set_east_asian_font(r, "宋体")
    r.font.size = Pt(10)
    r.font.color.rgb = RGBColor(0x66, 0x66, 0x66)

    add_heading(doc, "摘要", 2)
    add_p(
        doc,
        "本作品面向教学实验、室内移动机器人验证和嵌入式智能车应用，设计并实现了一套以 XMC7100 为下位实时控制核心、以 RDK X3 为上位 ROS2 计算平台的差速移动机器人控制系统。系统通过 3.3 V TTL UART 建立上、下位机通信链路：RDK X3 接收网页遥控、Nav2 或其他 ROS2 节点产生的 /cmd_vel 指令，将线速度和角速度转换为左右轮速度帧；XMC7100 固件完成帧解析、编码器测速、增量式 PID 闭环调速、PWM 电机驱动，并周期性回传轮速、IMU 和状态数据。上位机进一步解析反馈，发布 /odom、/imu 与 TF，为 SLAM 建图和导航闭环提供底盘状态。本设计保留了 OriginBot 风格的帧格式和 ROS2 主题接口，但底层控制器、运动控制、IMU 读取、异常保护与协议适配均基于本项目代码重新实现。作品的主要特点是软硬件分层清晰、通信协议轻量、控制周期明确、反馈链路完整，能够支撑手机遥控、键盘/手柄遥控、SLAM 建图和基于地图的室内导航实验。",
    )
    add_p(doc, "关键词：XMC7100；RDK X3；ROS2；差速移动机器人；UART 通信；PID 控制；SLAM")

    add_heading(doc, "目录", 1)
    for item in [
        "第一部分  作品概述",
        "第二部分  系统组成及功能说明",
        "第三部分  完成情况及性能参数",
        "第四部分  总结",
        "第五部分  参考文献",
    ]:
        add_p(doc, item)

    add_heading(doc, "第一部分  作品概述", 1)
    add_heading(doc, "1.1 功能与特性", 2)
    add_p(
        doc,
        "本作品实现了面向室内差速小车的完整控制链路。用户可通过手机浏览器访问 RDK X3 上运行的网页控制界面，发送前进、后退、左转、右转和停止命令；也可通过 ROS2 中的 /cmd_vel 主题接入键盘、手柄或导航栈。RDK X3 负责上层任务组织，包括网页服务、ROS2 消息发布、底盘里程计解析、IMU 数据换算、TF 发布、激光雷达接入、SLAM 建图与导航启动。XMC7100 负责实时控制，包括 UART 帧接收、命令校验、左右轮目标速度设置、编码器测速、PID 调速、PWM 输出和周期状态反馈。系统在软件上形成“任务规划/交互层、ROS2 中间层、串口协议层、实时控制层、执行与传感层”的分层结构，便于后续调试和扩展。",
    )
    add_image(doc, figs["architecture"], "图1  系统总体架构图")
    add_placeholder(doc, "整车全局实物照片", "建议放置小车正面、斜 45° 全局照片，体现 RDK X3、XMC7100、雷达、电机和电池安装位置。")

    add_heading(doc, "1.2 应用领域", 2)
    add_p(
        doc,
        "系统适用于嵌入式控制、机器人操作系统、移动机器人导航和软硬件协同设计课程中的实验平台，也可作为室内服务机器人、仓储巡检车、教学竞赛车和二次开发底盘的原型。XMC7100 侧强调确定性控制和底层安全，RDK X3 侧强调 Linux/ROS2 生态、传感器接入和高层算法运行，两者通过清晰协议解耦。该结构使同一底盘既可以用于基础运动控制实验，也可以扩展到 SLAM、路径规划、目标点导航和视觉感知任务。本文只描述本项目已实现的功能，不把参考网站中的其他功能写入本作品成果。",
    )

    add_heading(doc, "1.3 主要技术特点", 2)
    add_bullets(
        doc,
        [
            "双控制器分工：RDK X3 处理网页交互、ROS2 图和导航任务，XMC7100 处理毫秒级运动闭环。",
            "轻量串口协议：帧头、功能码、载荷长度、载荷、校验、帧尾组成固定结构，便于 MCU 端状态机解析。",
            "差速运动模型：上位机将 Twist 消息转换为左右轮速度，下位机按左右轮目标速度完成闭环控制。",
            "周期反馈闭环：XMC7100 每 40 ms 上报轮速、加速度、角速度与状态，上位机据此发布 /odom、/imu 和 TF。",
            "异常保护：串口错误或接收缓存异常触发急停和缓存清理，无速度指令超时后上位机底盘桥会发送停车帧。",
        ],
    )

    add_heading(doc, "1.4 主要性能指标", 2)
    add_table(
        doc,
        ["指标项", "当前实现参数", "说明"],
        [
            ["主控平台", "XMC7100 + RDK X3", "XMC7100 负责实时控制，RDK X3 负责 ROS2 与导航。"],
            ["通信链路", "UART，115200 bit/s，8N1", "RDK X3 侧默认 /dev/ttyS3，3.3 V TTL 电平。"],
            ["控制周期", "10 ms", "SysTick 触发 Motion_Control_10ms。"],
            ["状态反馈周期", "40 ms", "每 4 个控制周期上报轮速、IMU、状态帧。"],
            ["固件速度限幅", "1360 mm/s", "由 SPD_MM_S_MAX 限制载荷速度幅值。"],
            ["导航桥限速", "300 mm/s", "RDK X3 底盘桥参数 max_speed_mm_s。"],
            ["轮距参数", "0.165 m", "用于 Twist 与左右轮速度互换、里程计积分。"],
            ["里程计发布", "25 Hz", "xmc7100_base_odom_bridge publish_rate。"],
        ],
        widths=[1.35, 1.85, 3.15],
    )

    add_heading(doc, "1.5 主要创新点", 2)
    add_bullets(
        doc,
        [
            "完成 STM32 下位机角色到 XMC7100 平台的迁移，使电机控制、编码器反馈、IMU 采集和协议解析运行在 XMC7100 工程中。",
            "在 RDK X3 上实现兼容 ROS2 的底盘桥，将自定义 UART 帧与 /cmd_vel、/odom、/imu、/tf 等机器人接口连接起来。",
            "提供网页遥控与 ROS2 导航并存的控制入口，既可做调试，也可接入 SLAM 和 Nav2。",
            "将下位机 10 ms 控制、40 ms 反馈与上位机 25 Hz 状态发布分层设计，降低导航算法与底盘实时控制之间的耦合。",
        ],
    )

    add_heading(doc, "1.6 设计流程", 2)
    add_numbered(
        doc,
        [
            "分析原底盘控制需求，确定 XMC7100 负责实时运动控制、RDK X3 负责 ROS2 和导航。",
            "定义 UART 帧格式和功能码，保证速度命令、轮速反馈、IMU 数据和状态数据可双向传输。",
            "在 XMC7100 侧完成外设初始化、编码器测速、PID 调速、PWM 输出和 QMI8658 IMU 读取。",
            "在 RDK X3 侧完成底盘桥、网页遥控、雷达接入、SLAM、地图保存和导航启动脚本。",
            "联调 /cmd_vel、/odom、/imu、/scan、/tf 等主题，形成建图与导航实验流程。",
        ],
    )
    add_image(doc, figs["bringup"], "图2  设计与运行流程图")

    add_heading(doc, "第二部分  系统组成及功能说明", 1)
    add_p(doc, "本部分按照硬件、软件和通信接口三个层次说明系统组成。硬件上，RDK X3、XMC7100、差速底盘、编码器、IMU 和雷达构成基本实体；软件上，XMC7100 固件、RDK X3 Python 桥接程序、ROS2 话题、导航启动脚本和地图文件构成运行支撑。")

    add_heading(doc, "2.1 整体介绍", 2)
    add_p(
        doc,
        "系统整体采用上、下位机协同架构。RDK X3 作为上位机，对外提供手机网页控制和 ROS2 图接口；对内通过 UART 控制 XMC7100。XMC7100 作为下位机，直接连接电机驱动、编码器和 QMI8658 IMU，负责稳定执行速度命令并反馈运动状态。雷达通过 USB 串口接入 RDK X3 并发布 /scan，相机节点在当前 RDK X3 上也已运行。导航时，Nav2 或遥控节点发布 /cmd_vel，底盘桥把速度指令转换为 UART 运动帧；XMC7100 执行后回传反馈，上位机再计算里程计和 IMU 消息，形成导航闭环。",
    )
    add_image(doc, figs["rdk_flow"], "图3  RDK X3 与 XMC7100 ROS2 数据流")

    add_heading(doc, "2.2 硬件系统介绍", 2)
    add_heading(doc, "2.2.1 硬件整体介绍", 3)
    add_p(
        doc,
        "硬件由计算平台、实时控制平台、运动执行机构和传感器组成。RDK X3 运行 Ubuntu 20.04 与 ROS2/TROS 环境，实际板端无线地址为 192.168.0.106。XMC7100 工程基于 ModusToolbox，目标板配置为 APP_KIT_XMC71_EVK_LITE_V1，使用 GCC_ARM 工具链。XMC7100 通过 SCB UART 与 RDK X3 的 ttyS3 相连，通信电平为 3.3 V TTL。底盘采用左右两轮差速结构，编码器通过 TCPWM QuadDec 计数，电机由 TCPWM PWM 通道输出控制量。IMU 使用 QMI8658，通过 I2C 读取加速度和角速度。雷达通过 USB 转串口在 RDK X3 上形成 /dev/ydlidar 链接。",
    )
    add_placeholder(doc, "硬件整体连接图", "建议补充 RDK X3、XMC7100、雷达、电机驱动、编码器、IMU 和电池之间的实际接线照片或手绘连接图。")

    add_heading(doc, "2.2.2 机械设计介绍", 3)
    add_p(
        doc,
        "机械部分采用差速移动底盘。左右轮分别由独立电机驱动，通过编码器反馈轮速；轮距在软件中按 0.165 m 建模。差速结构的优点是控制模型简单、转向半径可通过左右轮速度差直接调节，适合室内低速导航和教学实验。机械设计需要保证两侧轮组与底盘中心线对称，雷达安装高度和视场无遮挡，RDK X3 与 XMC7100 固定牢靠，电源线和串口线不会干涉轮子运动。",
    )
    add_placeholder(doc, "机械结构实物图", "建议补充底盘俯视图、侧视图、雷达固定位置、电机与编码器安装局部照片。")

    add_heading(doc, "2.2.3 电路各模块介绍", 3)
    add_p(
        doc,
        "电路层面可以分为电源、主控、通信、执行和传感五类模块。电源模块为 RDK X3、XMC7100 与电机驱动提供稳定供电；主控模块由 XMC7100 承担底层控制；通信模块为 UART 连接，按照 TX、RX、GND 三线连接，使用 115200 bit/s、8 数据位、无校验、1 停止位；执行模块包含电机驱动与 PWM 输入；传感模块包含编码器计数输入、QMI8658 I2C 总线和上位机侧雷达 USB 串口。当前固件中蜂鸣器接口预留，LED 可由功能码 0x07 控制。",
    )
    add_placeholder(doc, "电路原理图或 PCB 截图", "建议补充 XMC7100 载板、UART 接线、电机驱动、编码器接口、I2C IMU 接口的 SCH/PCB 截图，并标出 TX/RX/GND、PWM、编码器 A/B 相。")

    add_heading(doc, "2.3 软件系统介绍", 2)
    add_heading(doc, "2.3.1 软件整体介绍", 3)
    add_p(
        doc,
        "软件系统分为 XMC7100 固件、RDK X3 上位机脚本和 ROS2 导航配置。XMC7100 固件的核心文件包括 main.c、originbot_platform.c、protocol.c、app_motion_control.c、pid.c、imu.c 和 Con_uart.c。main.c 负责初始化、主循环调度和周期任务；protocol.c 负责帧接收状态机与命令分发；app_motion_control.c 负责编码器测速、速度设定、PID 调用和轮速反馈；pid.c 实现增量式 PID 与限幅；imu.c 实现 QMI8658 初始化、寄存器读写、数据读取与异常状态记录；Con_uart.c 处理 UART、DMA、中断和错误恢复。RDK X3 侧主要脚本包括 rdkx3_phone_uart_bridge.py、xmc7100_base_bridge.py、originbot_nav/xmc7100_base_odom_bridge.py 以及 run_base.sh、run_lidar.sh、run_slam.sh、run_nav.sh 等运行脚本。",
    )
    add_table(
        doc,
        ["软件模块", "所在位置", "主要职责"],
        [
            ["主循环", "main.c", "平台初始化、10 ms 控制调度、40 ms 状态上报。"],
            ["协议解析", "protocol.c/h", "解析 0x55...0xBB 帧，处理运动、LED/蜂鸣器、PID 设置命令。"],
            ["运动控制", "app_motion_control.c/h", "编码器测速、目标速度设置、PID 调速、轮速反馈。"],
            ["PID 控制", "pid.c/h", "左右轮增量式 PID、参数更新、输出限幅。"],
            ["IMU 驱动", "imu.c/h", "QMI8658 初始化、读取加速度与角速度、诊断状态。"],
            ["平台抽象", "originbot_platform.c/h", "PWM、编码器、UART 发送、LED、电池和 IMU 接口。"],
            ["RDK 底盘桥", "xmc7100_base_odom_bridge.py", "Twist 转 UART，UART 反馈转 /odom、/imu、/tf。"],
            ["导航启动", "originbot_nav/*.sh", "加载 ROS 环境，启动底盘、雷达、SLAM、导航和地图保存。"],
        ],
        widths=[1.25, 2.05, 3.05],
    )

    add_heading(doc, "2.3.2 软件各模块介绍", 3)
    add_p(
        doc,
        "XMC7100 固件启动后首先调用 OriginBot_Platform_Init 完成外设初始化，包括 Device Configurator 生成配置、I2C、PWM、编码器、IMU 与 UART。随后初始化 PID 参数并使能中断。SysTick 按 10 ms 产生周期标志，主循环持续处理上位机命令和 UART 事件。当存在 10 ms 标志时，Motion_Control_10ms 读取编码器变化量并换算轮速，若目标速度非零，则把设定速度和反馈速度送入左右轮 PID；若目标速度为零，则关闭 PWM 并复位 PID 累计项。每 40 ms，固件上报轮速、加速度、陀螺仪、角度占位和状态帧，使 RDK X3 能够建立里程计和状态监控。",
    )
    add_image(doc, figs["firmware"], "图4  XMC7100 固件主循环与周期任务")
    add_p(
        doc,
        "协议解析采用逐字节状态机。状态机首先等待帧头 0x55，然后校验功能码是否属于当前支持集合，再读取 payload_len 并依据长度接收剩余字节。当帧尾为 0xBB 且载荷校验正确时，主循环调用 Parse_Cmd_Data 分发命令。运动命令功能码为 0x01，载荷长度 6 字节，左右轮均由方向字节和 16 位速度幅值组成。LED/蜂鸣器/IMU 校准命令为 0x07，左右 PID 参数更新分别为 0x08 和 0x09。下位机反馈采用同一帧结构，其中 0x02 为轮速反馈，0x03 和 0x04 为 IMU 原始值，0x06 为电池和 IMU 状态。",
    )
    add_image(doc, figs["protocol"], "图5  串口协议帧结构")
    add_p(
        doc,
        "运动学上，上位机将 ROS2 Twist 消息转换为左右轮速度：左轮速度为 (v - ωL/2)×1000，右轮速度为 (v + ωL/2)×1000，其中 v 为线速度，ω 为角速度，L 为轮距 0.165 m，单位从 m/s 转为 mm/s。下位机编码器速度换算使用 ENCODER_CNT_10MS_2_SPD_MM_S，参数包括减速后每圈 2340 个计数和轮周长 21.36283 cm。里程计积分时，上位机根据反馈轮速得到 v=(vl+vr)/2 和 ω=(vr-vl)/L，并对位姿 x、y、θ 进行离散积分，再发布 /odom 与 TF。",
    )
    add_placeholder(doc, "关键代码截图", "建议补充 main.c 主循环、protocol.c 帧状态机、app_motion_control.c 运动控制、xmc7100_base_odom_bridge.py 里程计积分等关键代码截图。")

    add_heading(doc, "2.4 通信协议与数据接口说明", 2)
    add_table(
        doc,
        ["方向", "功能码", "载荷", "作用"],
        [
            ["RDK -> XMC", "0x01", "left_dir,left_l,left_h,right_dir,right_l,right_h", "设置左右轮目标速度。"],
            ["RDK -> XMC", "0x07", "LED、蜂鸣器、IMU 校准控制位", "控制指示灯、蜂鸣器并触发 IMU 重新初始化。"],
            ["RDK -> XMC", "0x08/0x09", "Kp, Ki, Kd，按 1000 倍整数传输", "在线更新左/右轮 PID 参数。"],
            ["XMC -> RDK", "0x02", "左右轮实际速度", "用于 /odom 计算和底盘状态反馈。"],
            ["XMC -> RDK", "0x03", "ax, ay, az 原始 16 位值", "用于上位机发布 /imu 线加速度。"],
            ["XMC -> RDK", "0x04", "gx, gy, gz 原始 16 位值", "用于上位机发布 /imu 角速度。"],
            ["XMC -> RDK", "0x05", "当前为 0", "角度帧占位，不作为可信姿态来源。"],
            ["XMC -> RDK", "0x06", "电池、IMU 在线状态、地址、WHO_AM_I、错误码", "状态诊断。"],
        ],
        widths=[1.1, 0.9, 2.55, 1.8],
    )

    add_heading(doc, "第三部分  完成情况及性能参数", 1)
    add_heading(doc, "3.1 整体介绍", 2)
    add_p(
        doc,
        "当前作品已经形成可运行的软件与硬件协同方案。XMC7100 固件完成底层运动控制，RDK X3 端完成 ROS2 桥接、网页遥控和导航运行脚本。远程 RDK X3 上已确认存在 rdkx3_phone_uart_bridge.py、xmc7100_base_bridge.py、originbot_nav/xmc7100_base_odom_bridge.py、originbot_nav 参数文件和地图文件；串口设备包括 /dev/ttyS3 与 /dev/ydlidar，其中 /dev/ydlidar 指向 USB 雷达串口。当前 RDK X3 ROS2 环境中相机节点已运行，底盘桥和导航脚本属于按实验流程手动启动的模块，未设置 systemd 或 crontab 自启动。",
    )
    add_placeholder(doc, "整机实物正面照片", "请补充小车正面全局照片。")
    add_placeholder(doc, "整机实物斜 45° 照片", "请补充能同时看到上位机、下位机、雷达、电机和电池布置的照片。")

    add_heading(doc, "3.2 工程成果", 2)
    add_heading(doc, "3.2.1 机械成果", 3)
    add_p(
        doc,
        "机械成果以差速移动底盘为主体，能够承载 RDK X3、XMC7100 控制板、雷达、电池和电机驱动模块。差速底盘使运动控制转化为左右轮速度控制，便于下位机在 10 ms 周期内独立完成调速闭环。机械设计的重点在于轮距标定、传感器安装位置、线束固定和底盘重心分布。后续补充实物图片后，可在本节标注轮距、雷达高度、电池位置和控制板固定方式。",
    )
    add_placeholder(doc, "机械成果照片", "请补充底盘、轮组、电机、雷达固定件等实物图片。")

    add_heading(doc, "3.2.2 电路成果", 3)
    add_p(
        doc,
        "电路成果包括 RDK X3 与 XMC7100 的 UART 连接、XMC7100 与电机驱动的 PWM 连接、编码器输入连接、QMI8658 I2C 连接以及电源分配。软件已按 3.3 V TTL 串口设计，RDK X3 端默认使用 ttyS3，雷达使用 /dev/ydlidar。XMC7100 端通过 Con_UART 通道收发数据，串口错误、DMA 错误或帧错误会触发 Motion_Emergency_Stop，从而降低通信异常导致失控的风险。",
    )
    add_placeholder(doc, "电路成果照片", "请补充 XMC7100 载板、RDK X3、串口连接、电机驱动连接、电源模块的实物照片或示波器/逻辑分析仪截图。")

    add_heading(doc, "3.2.3 软件成果", 3)
    add_p(
        doc,
        "软件成果包括嵌入式固件、上位机桥接脚本和 ROS2 运行配置三类。固件部分已实现命令解析、速度闭环、状态反馈和 IMU 诊断；上位机部分已实现网页遥控、/cmd_vel 到 UART 的转换、UART 反馈到 /odom 与 /imu 的转换；导航配置部分包括雷达参数、Nav2 参数、地图文件和启动脚本。手机网页遥控脚本默认监听 0.0.0.0:8000，支持按住按钮连续发送命令并在松手、页面失焦或页面卸载时发送 stop，适合作为底盘调试入口。",
    )
    add_placeholder(doc, "软件界面截图", "请补充手机网页控制界面、ROS2 topic list、RViz 建图/导航界面等截图。")

    add_heading(doc, "3.3 特性成果", 2)
    add_table(
        doc,
        ["功能/特性", "完成情况", "验证方式", "备注"],
        [
            ["手机网页遥控", "已实现", "访问 RDK X3:8000，发送方向命令", "默认发布 /cmd_vel，也支持串口直连模式。"],
            ["ROS2 底盘桥", "已实现", "运行 run_base.sh 后订阅 /cmd_vel", "发布 /odom、/imu、/tf。"],
            ["串口协议", "已实现", "双向 0x55...0xBB 帧", "含校验与帧尾检查。"],
            ["运动闭环", "已实现", "10 ms 读取编码器并 PID 调速", "左右轮独立闭环。"],
            ["IMU 采集", "已实现", "QMI8658 WHO_AM_I 与数据读取", "状态帧包含错误码。"],
            ["SLAM/导航脚本", "已实现脚本", "run_lidar/run_slam/run_nav", "需要按现场传感器和地图联调。"],
            ["异常停车", "已实现", "通信错误、无命令超时触发停车", "下位机急停与上位机 keepalive 均存在。"],
        ],
        widths=[1.25, 1.05, 2.4, 1.65],
    )
    add_placeholder(doc, "性能测试照片或数据图", "请补充直线行驶、原地旋转、建图、目标点导航等测试场景照片；如有测距、速度、建图精度数据，也可补充曲线或表格。")

    add_heading(doc, "3.4 参数与测试结果说明", 2)
    add_p(
        doc,
        "由于比赛报告模板要求以实物照片和量化指标说明完成情况，本节保留测试数据补充位置。当前可从代码确认的参数包括：固件控制周期 10 ms，反馈周期 40 ms，上位机里程计发布 25 Hz，通信速率 115200 bit/s，轮距 0.165 m，编码器减速后每圈 2340 计数，轮周长 21.36283 cm，固件速度限幅 1360 mm/s，导航桥默认限速 300 mm/s。现场调试完成后，建议补充直线 1 m 误差、原地旋转 360° 误差、平均通信延迟、建图闭环误差和目标点导航到达误差。",
    )
    add_table(
        doc,
        ["测试项目", "建议记录指标", "当前文档状态"],
        [
            ["直线行驶", "1 m 或 2 m 行驶距离误差、偏航角变化", "待补充现场测试数据"],
            ["原地旋转", "目标角度与实际角度误差", "待补充现场测试数据"],
            ["网页遥控", "命令响应是否稳定、松手是否停车", "待补充截图或视频帧"],
            ["SLAM 建图", "地图完整性、墙体重合度、/tf 是否连续", "待补充 RViz 截图"],
            ["Nav2 导航", "目标点到达误差、避障表现", "待补充实验照片"],
        ],
        widths=[1.45, 3.0, 1.9],
    )

    add_heading(doc, "第四部分  总结", 1)
    add_heading(doc, "4.1 可扩展之处", 2)
    add_p(
        doc,
        "后续可从四个方向扩展。第一，完善底盘参数标定，将轮径、轮距、编码器计数和 PID 参数形成可记录的标定流程，提高里程计一致性。第二，增加更完整的安全机制，例如低电量检测、急停输入、通信心跳计数和故障码上报。第三，扩展传感器融合，在 RDK X3 上引入 EKF，将轮速里程计、IMU 和外部定位信息进行融合，降低单一编码器积分漂移。第四，改进工程化部署，把 run_base、run_lidar、run_nav 等脚本封装成可选服务，并增加日志记录、启动自检和参数版本管理。以上扩展不改变当前作品的基本架构，而是在已有 XMC7100 实时控制和 RDK X3 ROS2 上位机框架上继续增强。",
    )
    add_heading(doc, "4.2 心得体会", 2)
    add_p(
        doc,
        "本作品的研发重点不在单一模块，而在上位机和下位机之间建立稳定、可解释、可调试的系统边界。XMC7100 的优势在于实时外设控制，适合处理 PWM、编码器、I2C 和毫秒级控制循环；RDK X3 的优势在于 Linux 与 ROS2 生态，适合处理网页服务、话题通信、雷达、相机和导航算法。将两者通过轻量 UART 协议连接后，系统既保留了 MCU 对运动控制的确定性，也获得了 ROS2 对复杂机器人任务的组织能力。",
    )
    add_p(
        doc,
        "调试过程中，通信协议的完整性比单纯传输速度更重要。帧头、长度、校验和帧尾可以帮助下位机从串口字节流中恢复边界，错误处理和急停逻辑可以避免异常数据直接驱动电机。运动控制方面，编码器符号、轮速单位、轮距参数和 PID 输出限幅必须保持一致，否则上位机里程计会出现尺度或方向错误。导航方面，/cmd_vel、/odom、/imu、/scan 和 /tf 的关系必须清楚，任何一个话题的帧名、频率或单位不一致，都会影响建图和路径规划效果。",
    )
    add_p(
        doc,
        "本项目还体现了嵌入式工程从“能跑”到“可说明”的过程。代码中每个参数都应能对应到物理意义：10 ms 对应控制周期，40 ms 对应状态反馈，0.165 m 对应轮距，2340 对应编码器每圈计数，115200 bit/s 对应上、下位机通信速率。论文写作时也需要遵守这一原则：凡是写成功能，必须能在本项目源码或 RDK X3 现场结构中找到依据；参考网站只用于补充背景，不把未实现功能写成自己的成果。后续补充实物图和测试数据后，本报告可以更加完整地呈现作品的工程闭环。",
    )
    add_heading(doc, "4.3 作品声明", 2)
    add_p(
        doc,
        "本文所述功能以当前 XMC7100 本地工程和 RDK X3 现场扫描到的项目结构为依据。OriginBot 官方资料和 XMC7100 载板公开资料仅作为背景知识与接口理解参考。本文没有把参考资料中的额外功能写入本作品已实现功能。本文档撰写过程中使用 AI 辅助进行材料整理、结构组织和语言润色，技术事实由项目源码、RDK X3 目录结构和用户提供资料约束。",
    )

    add_heading(doc, "第五部分  参考文献", 1)
    add_references(doc)

    doc.save(DOCX_OUT)
    copy_template_image_headers(DOCX_OUT)


if __name__ == "__main__":
    build_doc()
    print(DOCX_OUT)
