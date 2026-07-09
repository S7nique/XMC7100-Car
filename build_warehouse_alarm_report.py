from __future__ import annotations

from pathlib import Path
from typing import Iterable
from zipfile import ZIP_DEFLATED, ZipFile

from PIL import Image, ImageDraw
from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.shared import Cm, Pt

import build_report as base


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "paper_output"
FIG = OUT / "warehouse_alarm_figures"
OUT.mkdir(exist_ok=True)
FIG.mkdir(exist_ok=True)

TEMPLATE = ROOT / "contest_template.docx"
DOCX_ASCII = OUT / "warehouse_alarm_report_new.docx"
TITLE = "基于XMC7100的仓储巡视小车与多源传感融合报警系统"


def save_fig(img: Image.Image, name: str) -> Path:
    path = FIG / name
    img.save(path, "PNG")
    return path


def box(d: ImageDraw.ImageDraw, xy, text, fill="#F8FAFC", outline="#2563EB", font_size=23):
    base.draw_box(d, xy, text, fill=fill, outline=outline, font_size=font_size)


def make_figures() -> dict[str, Path]:
    figs: dict[str, Path] = {}
    title_font = base.get_font(34)
    note_font = base.get_font(21)

    img = Image.new("RGB", (1800, 980), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "作品论证链与边界", fill="#111827", font=title_font)
    items = [
        (70, 170, 360, 320, "仓储需求\n巡检移动、环境异常发现\n低成本可复现平台"),
        (440, 170, 730, 320, "技术矛盾\n上层导航灵活\n底层控制需实时可靠"),
        (810, 170, 1100, 320, "系统方案\nRDK X3 负责交互/导航\nXMC7100 负责实时闭环"),
        (1180, 170, 1470, 320, "多源报警\n烟雾、IMU、里程计\n状态帧与蓝牙通知接口"),
        (810, 540, 1100, 690, "证据边界\n代码已证明底盘链路\n烟雾/蓝牙保留实物与代码补充位"),
        (440, 540, 730, 690, "工程价值\n分层清晰、可调试\n便于仓储巡视扩展"),
    ]
    for x1, y1, x2, y2, txt in items:
        box(d, (x1, y1, x2, y2), txt, fill="#F8FAFC", outline="#2563EB")
    for i in range(3):
        base.draw_arrow(d, (items[i][2], 245), (items[i + 1][0], 245), "#1F2937")
    base.draw_arrow(d, (1325, 320), (955, 540), "#1F2937")
    base.draw_arrow(d, (810, 615), (730, 615), "#1F2937")
    d.text(
        (70, 790),
        "一句话论点：本作品面向仓储巡视，把 RDK X3 的交互、ROS2 桥接和导航组织能力，与 XMC7100 的实时底盘闭环、串口反馈和多源报警接口结合，形成可扩展的移动巡视与异常告警系统。",
        fill="#1F2937",
        font=note_font,
    )
    figs["argument"] = save_fig(img, "fig01_argument_boundary.png")

    img = Image.new("RGB", (1800, 1080), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "仓储巡视小车分层架构", fill="#111827", font=title_font)
    layers = [
        (140, 120, 1660, 230, "应用层：手机网页遥控、仓储巡视任务、异常报警展示、Nav2 目标点导航"),
        (140, 270, 1660, 380, "ROS2 层：/cmd_vel、/odom、/imu、/scan、/tf、/map 及导航脚本"),
        (140, 420, 1660, 530, "通信层：RDK X3 /dev/ttyS3 与 XMC7100 UART，115200 bit/s，0x55...0xBB 帧"),
        (140, 570, 1660, 680, "实时控制层：XMC7100 10 ms 控制周期、编码器测速、增量式 PID、PWM 输出"),
        (140, 720, 1660, 830, "传感与报警层：编码器、QMI8658 IMU、激光雷达、相机、烟雾传感器、蓝牙模块"),
        (140, 870, 1660, 980, "执行与安全层：左右轮电机、急停恢复、状态上报、声光/蓝牙报警接口"),
    ]
    colors = ["#E0F2FE", "#DBEAFE", "#EDE9FE", "#DCFCE7", "#FEF3C7", "#FEE2E2"]
    for idx, (x1, y1, x2, y2, txt) in enumerate(layers):
        box(d, (x1, y1, x2, y2), txt, fill=colors[idx], outline="#334155", font_size=25)
        if idx < len(layers) - 1:
            base.draw_arrow(d, (900, y2), (900, layers[idx + 1][1]), "#334155")
    figs["layer"] = save_fig(img, "fig02_layer_architecture.png")

    img = Image.new("RGB", (1800, 1040), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "多源传感融合报警逻辑", fill="#111827", font=title_font)
    nodes = [
        (80, 160, 360, 290, "烟雾传感器\n阈值/浓度状态\n待补充型号与接线"),
        (80, 390, 360, 520, "IMU 状态\n加速度、角速度\nQMI8658 在线诊断"),
        (80, 620, 360, 750, "底盘状态\n轮速、里程计\n通信错误/急停"),
        (560, 280, 900, 630, "融合判定层\n状态归一化\n阈值判断\n时间去抖\n优先级分类"),
        (1120, 160, 1450, 290, "本地报警\nLED/蜂鸣器接口\n0x07 资源控制"),
        (1120, 390, 1450, 520, "远程报警\nRDK X3 网页/ROS2 日志\n蓝牙模块通知接口"),
        (1120, 620, 1450, 750, "安全动作\n停止底盘\n记录异常\n等待人工确认"),
    ]
    for idx, (x1, y1, x2, y2, txt) in enumerate(nodes):
        fill = "#ECFEFF" if idx < 3 else "#F0FDF4" if idx == 3 else "#FFF7ED"
        outline = "#0891B2" if idx < 3 else "#059669" if idx == 3 else "#EA580C"
        box(d, (x1, y1, x2, y2), txt, fill=fill, outline=outline, font_size=24)
    for y in (225, 455, 685):
        base.draw_arrow(d, (360, y), (560, 455), "#155E75")
    for y in (225, 455, 685):
        base.draw_arrow(d, (900, 455), (1120, y), "#7C2D12")
    d.text(
        (90, 870),
        "说明：当前源码已证明底盘、IMU、状态帧和资源控制链路；烟雾传感器与蓝牙模块按用户项目需求写入系统方案，实物型号、接线、阈值和代码截图在正文中保留补充位置。",
        fill="#1F2937",
        font=note_font,
    )
    figs["fusion"] = save_fig(img, "fig03_sensor_fusion_alarm.png")

    img = Image.new("RGB", (1900, 760), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "UART 帧结构与功能码", fill="#111827", font=title_font)
    cells = [
        ("帧头\n0x55", 190, "#DBEAFE"),
        ("功能码\nfunc_id", 230, "#E0E7FF"),
        ("长度\npayload_len", 270, "#EDE9FE"),
        ("载荷\npayload", 470, "#DCFCE7"),
        ("校验\nsum(payload)&0xFF", 340, "#FEF3C7"),
        ("帧尾\n0xBB", 200, "#FEE2E2"),
    ]
    x = 90
    for text, w, fill in cells:
        box(d, (x, 220, x + w, 370), text, fill=fill, outline="#475569", font_size=25)
        x += w + 14
    lines = [
        "RDK -> XMC7100：0x01 轮速命令，0x07 LED/蜂鸣器/IMU 校准，0x08/0x09 左右 PID 参数。",
        "XMC7100 -> RDK：0x02 轮速反馈，0x03 加速度，0x04 陀螺仪，0x05 角度占位，0x06 状态反馈。",
        "报警扩展：烟雾与蓝牙可复用状态帧或新增报警功能码；正式编码需以后续源码和实物测试为准。",
    ]
    for i, line in enumerate(lines):
        d.text((92, 455 + i * 46), line, fill="#1F2937", font=note_font)
    figs["protocol"] = save_fig(img, "fig04_uart_protocol.png")

    img = Image.new("RGB", (1800, 1120), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "XMC7100 固件控制与报警调度流程", fill="#111827", font=title_font)
    steps = [
        (650, 110, 1080, 210, "平台初始化\ncycfg、PWM、编码器、I2C、UART"),
        (650, 270, 1080, 370, "PID 初始化\nKp=0.8, Ki=0.002, Kd=1.0"),
        (650, 430, 1080, 530, "SysTick 10 ms\n产生控制调度标志"),
        (130, 680, 500, 820, "UART 接收状态机\n帧头、功能码、长度、校验、帧尾"),
        (610, 680, 980, 820, "运动闭环\n编码器差分测速 + PID + PWM"),
        (1090, 680, 1460, 820, "多源状态采集\nIMU、状态帧、烟雾接口待补充"),
        (610, 930, 980, 1030, "异常处理\n通信错误/烟雾阈值/急停策略"),
    ]
    for x1, y1, x2, y2, txt in steps:
        box(d, (x1, y1, x2, y2), txt, fill="#F8FAFC", outline="#0F766E", font_size=23)
    base.draw_arrow(d, (865, 210), (865, 270), "#0F172A")
    base.draw_arrow(d, (865, 370), (865, 430), "#0F172A")
    base.draw_arrow(d, (865, 530), (315, 680), "#0F172A")
    base.draw_arrow(d, (865, 530), (795, 680), "#0F172A")
    base.draw_arrow(d, (865, 530), (1275, 680), "#0F172A")
    base.draw_arrow(d, (795, 820), (795, 930), "#0F172A")
    base.draw_arrow(d, (1275, 820), (980, 980), "#0F172A")
    d.text((130, 870), "输入：上位机轮速/PID/资源控制帧", fill="#374151", font=note_font)
    d.text((1060, 870), "输出：0x02/0x03/0x04/0x06 与报警状态", fill="#374151", font=note_font)
    figs["firmware"] = save_fig(img, "fig05_xmc_firmware_alarm_flow.png")

    img = Image.new("RGB", (1800, 980), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "RDK X3 ROS2 桥接、导航与报警数据流", fill="#111827", font=title_font)
    boxes = [
        (80, 150, 380, 270, "手机网页\nHTTP 8000\n遥控/报警查看"),
        (80, 390, 380, 510, "Nav2/键盘/手柄\n/cmd_vel"),
        (530, 250, 920, 430, "底盘桥\nTwist -> 左右轮速度\nUART -> Odom/IMU/状态"),
        (1090, 150, 1410, 270, "XMC7100\n实时底盘与报警接口"),
        (1090, 390, 1410, 510, "状态发布\n/odom /imu /tf\n报警日志/蓝牙通知"),
        (530, 650, 920, 790, "激光雷达与相机\n/scan /image_raw"),
        (1090, 650, 1410, 790, "SLAM 与导航\n/map /path /goal"),
    ]
    for x1, y1, x2, y2, txt in boxes:
        box(d, (x1, y1, x2, y2), txt, fill="#F7FAFC", outline="#7C3AED", font_size=23)
    base.draw_arrow(d, (380, 210), (530, 300), "#312E81")
    base.draw_arrow(d, (380, 450), (530, 390), "#312E81")
    base.draw_arrow(d, (920, 340), (1090, 210), "#312E81")
    base.draw_arrow(d, (1090, 450), (920, 390), "#312E81")
    base.draw_arrow(d, (920, 720), (1090, 720), "#312E81")
    base.draw_arrow(d, (1250, 650), (1250, 510), "#312E81")
    d.text((940, 286), "UART /dev/ttyS3", fill="#374151", font=note_font)
    d.text((930, 478), "反馈解析、积分与报警转发", fill="#374151", font=note_font)
    figs["rdk"] = save_fig(img, "fig06_rdk_ros2_alarm_flow.png")

    img = Image.new("RGB", (1800, 920), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "验证计划与待补充证据", fill="#111827", font=title_font)
    tests = [
        (90, 170, 400, 300, "通信验证\n帧收发、校验错误、急停"),
        (500, 170, 810, 300, "运动验证\n直线、转向、速度阶跃"),
        (910, 170, 1220, 300, "传感验证\n/odom、/imu、烟雾阈值"),
        (1320, 170, 1630, 300, "报警验证\nLED/蜂鸣器/蓝牙/网页提示"),
        (300, 520, 590, 650, "待补充\n实物照片"),
        (705, 520, 995, 650, "待补充\n代码截图"),
        (1110, 520, 1400, 650, "待补充\n测试曲线/表格"),
    ]
    for x1, y1, x2, y2, txt in tests:
        fill = "#ECFDF5" if y1 < 400 else "#FFF7ED"
        outline = "#059669" if y1 < 400 else "#EA580C"
        box(d, (x1, y1, x2, y2), txt, fill=fill, outline=outline, font_size=24)
    for i in range(3):
        base.draw_arrow(d, (tests[i][2], 235), (tests[i + 1][0], 235), "#064E3B")
    d.text(
        (150, 760),
        "说明：已实现功能以源码和 RDK X3 项目结构为证据；没有现场量化数据的项目在正文中保留占位，等待补充照片、截图和测试记录。",
        fill="#1F2937",
        font=note_font,
    )
    figs["validation"] = save_fig(img, "fig07_validation_plan.png")
    return figs


def p(doc: Document, text: str = "", style: str | None = None, align=None, bold: bool = False):
    para = doc.add_paragraph(style=style)
    if align is not None:
        para.alignment = align
    run = para.add_run(text)
    base.set_east_asian_font(run, "宋体")
    run.bold = bold
    return para


def heading(doc: Document, text: str, level: int = 1) -> None:
    base.add_heading(doc, text, level)


def bullets(doc: Document, items: Iterable[str]) -> None:
    for item in items:
        para = doc.add_paragraph(style="List Paragraph")
        run = para.add_run(f"• {item}")
        base.set_east_asian_font(run, "宋体")


def numbered(doc: Document, items: Iterable[str]) -> None:
    for i, item in enumerate(items, 1):
        para = doc.add_paragraph(style="List Paragraph")
        run = para.add_run(f"{i}. {item}")
        base.set_east_asian_font(run, "宋体")


def table(doc: Document, headers: list[str], rows: list[list[str]], widths: list[float] | None = None) -> None:
    base.add_table(doc, headers, rows, widths)


def image(doc: Document, path: Path, caption: str, width: float = 6.15) -> None:
    base.add_image(doc, path, caption, width)


def placeholder(doc: Document, title: str, detail: str) -> None:
    base.add_placeholder(doc, title, detail)


def copy_template_headers_all(docx_path: Path) -> None:
    tmp = docx_path.with_suffix(".tmp.docx")
    with ZipFile(TEMPLATE, "r") as src:
        header_xml = src.read("word/header2.xml").decode("utf-8")
        header_rel = src.read("word/_rels/header2.xml.rels").decode("utf-8")
        header_img = src.read("word/media/image1.png")
    repl = {
        "word/header1.xml": header_xml,
        "word/header2.xml": header_xml,
        "word/header3.xml": header_xml,
        "word/_rels/header1.xml.rels": header_rel,
        "word/_rels/header2.xml.rels": header_rel,
        "word/_rels/header3.xml.rels": header_rel,
        "word/media/image1.png": header_img,
    }
    written = set()
    with ZipFile(docx_path, "r") as zin, ZipFile(tmp, "w", ZIP_DEFLATED) as zout:
        for item in zin.infolist():
            data = zin.read(item.filename)
            if item.filename in repl:
                val = repl[item.filename]
                data = val.encode("utf-8") if isinstance(val, str) else val
                written.add(item.filename)
            zout.writestr(item, data)
        for filename, val in repl.items():
            if filename not in written:
                data = val.encode("utf-8") if isinstance(val, str) else val
                zout.writestr(filename, data)
    tmp.replace(docx_path)


def references() -> list[str]:
    return [
        "OriginBot. OriginBot 智能机器人开源套件[EB/OL]. https://www.originbot.org/，访问日期：2026-07-09.",
        "OriginBot. 控制器通信协议说明[EB/OL]. https://www.originbot.org/manual/protocol_description.html，访问日期：2026-07-09.",
        "OriginBot. SLAM 地图构建[EB/OL]. https://www.originbot.org/application/slam.html，访问日期：2026-07-09.",
        "OriginBot. 自主导航[EB/OL]. https://www.originbot.org/application/navigation.html，访问日期：2026-07-09.",
        "OriginBot. 芯启开发板资料[EB/OL]. https://www.originbot.org/reference/xq_XMC7100.html，访问日期：2026-07-09.",
        "武汉精锐微控科技有限公司. 芯启_XMC7100主板设计资料仓库[EB/OL]. https://gitee.com/ps-micro/infineon_xmc7100_carrier_board，访问日期：2026-07-09.",
        "胡春旭. ROS机器人开发实践[M]. 北京：机械工业出版社，2018.",
        "蔡自兴. 机器人学[M]. 北京：清华大学出版社，2009.",
        "王耀南, 孙炜. 机器人智能控制工程[M]. 北京：科学出版社，2004.",
        "谭民, 王硕. 机器人技术研究进展[J]. 自动化学报，2013.",
        "李德毅, 王树良. 人工智能导论[M]. 北京：中国科学技术出版社，2018.",
        "李群明, 刘建业. 传感器原理及应用[M]. 北京：电子工业出版社，2017.",
        "Infineon Technologies. XMC7000 MCU GPIO pins code example and ModusToolbox documentation[EB/OL]. https://github.com/Infineon/mtb-example-pdl-xmc7000-gpio-pins，访问日期：2026-07-09.",
        "Macenski S, Foote T, Gerkey B, et al. Robot Operating System 2: Design, architecture, and uses in the wild[J/OL]. Science Robotics, 2022.",
        "Hess W, Kohler D, Rapp H, Andor D. Real-time loop closure in 2D LIDAR SLAM[C]. IEEE ICRA, 2016.",
        "Durrant-Whyte H, Bailey T. Simultaneous localization and mapping: Part I[J]. IEEE Robotics & Automation Magazine, 2006.",
    ]


def build_doc() -> Path:
    figs = make_figures()
    doc = Document(str(TEMPLATE))
    base.clear_body(doc)
    base.set_doc_styles(doc)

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
    base.add_page_number(footer)

    heading(doc, "作品名称", 2)
    title_p = doc.add_paragraph()
    title_p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r = title_p.add_run(TITLE)
    base.set_east_asian_font(r, "黑体")
    r.font.size = Pt(18)
    r.bold = True
    p(doc, "（不出现学校名称、指导教师等身份信息）", align=WD_ALIGN_PARAGRAPH.CENTER)

    heading(doc, "摘要", 2)
    p(
        doc,
        "仓储巡视场景要求移动平台在货架通道、库房角落和重点风险区域内稳定移动，同时能够对环境异常进行及时感知和告警。围绕这一需求，本文设计并整理了一套基于 XMC7100 的仓储巡视小车与多源传感融合报警系统。系统以 XMC7100 作为下位实时控制器，完成 UART 协议解析、编码器测速、增量式 PID 轮速闭环、PWM 电机驱动、QMI8658 IMU 读取、周期状态反馈以及烟雾传感器和本地声光报警接口的扩展设计；以 RDK X3 作为上位计算平台，完成手机网页遥控、ROS2 /cmd_vel 指令转发、UART 反馈解析、/odom 与 /imu 发布、TF 维护、激光雷达 SLAM 和 Nav2 导航脚本组织，并预留蓝牙模块用于近场报警通知或调试。两端通过 115200 bit/s 串口和 0x55...0xBB 二进制帧格式连接，形成“巡视任务/遥控指令 - ROS2 主题 - 串口协议 - 下位机闭环 - 多源状态反馈 - 报警输出”的完整链路。本文依据当前 XMC7100 本地工程和已扫描的 RDK X3 项目结构，详细说明系统架构、硬件组成、软件模块、通信协议、控制流程、报警逻辑和验证计划；OriginBot 与 XMC7100 载板公开资料仅作为知识背景，不作为本文功能完成情况的依据。对于尚未提供的实物照片、烟雾/蓝牙接线图、关键代码截图和量化测试曲线，文中保留了明确补充位置。作品的核心价值在于将高层导航应用、底层实时运动控制和仓储安全感知解耦，使小车既可完成底盘调试与仓储巡视，又可作为多源传感融合报警系统的可扩展原型。",
    )
    p(doc, "关键词：XMC7100；RDK X3；仓储巡视；多源传感融合；烟雾报警；蓝牙模块；ROS2；UART 通信；PID 控制")

    heading(doc, "术语与论证边界", 1)
    table(doc, ["规范术语", "本文含义", "证据边界"], [
        ["仓储巡视小车", "以差速底盘为运动载体，面向库房巡检、环境状态查看和异常报警的移动平台", "运动链路依据 XMC7100 源码和 RDK X3 项目；仓储外观、现场路径和实物照片需补充。"],
        ["XMC7100 下位机", "运行本项目 C 固件的实时运动控制器", "依据 main.c、protocol.c、app_motion_control.c、pid.c、imu.c、Con_uart.c 等源码。"],
        ["RDK X3 上位机", "运行网页遥控、ROS2 桥接、雷达、SLAM 与导航脚本的计算平台", "依据此前扫描到的 /root 目录脚本和 originbot_nav 结构。"],
        ["多源传感融合报警", "把底盘状态、IMU、烟雾传感器、雷达/相机和通信状态统一为异常判定输入", "底盘、IMU、雷达/相机链路有项目结构依据；烟雾与蓝牙按用户要求纳入，需补充型号、接线和代码截图。"],
        ["蓝牙模块", "用于近场报警通知、手机调试或报警状态转发的通信扩展模块", "当前 XMC7100 源码未发现以蓝牙命名的模块，本文写作时保留实现证据补充位。"],
    ], widths=[1.55, 2.35, 2.4])
    image(doc, figs["argument"], "图1  作品论证链与系统边界")

    heading(doc, "第一部分 作品概述", 1)
    heading(doc, "1.1 功能与特性", 2)
    p(
        doc,
        "本作品面向仓储巡视与异常报警应用，将移动机器人底盘控制、上位机导航组织和多源感知报警三类能力组织在同一套工程中。运动控制方面，RDK X3 侧网页遥控或 ROS2 导航栈发布 /cmd_vel，底盘桥接脚本把线速度和角速度转换为左右轮速度，再通过 UART 发送给 XMC7100；XMC7100 固件解析命令后执行编码器测速、PID 调速和 PWM 输出。状态反馈方面，XMC7100 周期上报轮速、加速度、角速度和状态信息，RDK X3 将其解析为 /odom、/imu 和 TF，为建图与导航提供基础。报警功能方面，系统将烟雾传感器、本地 LED/蜂鸣器接口、IMU 状态、通信异常和蓝牙通知接口纳入统一设计，使仓储巡视小车不仅能够移动和建图，也能够围绕环境异常进行提示和处置。",
    )
    p(
        doc,
        "与把全部逻辑集中在上位机或 MCU 中的方案相比，本作品采用分层方式：RDK X3 保留 Linux、网页服务、ROS2、雷达、相机、SLAM 和导航等高层能力；XMC7100 负责毫秒级外设访问、串口帧解析、编码器闭环和执行安全。这样的职责划分使调试路径更清晰：如果小车运动异常，优先检查 XMC7100 的轮速反馈和 PWM；如果导航不稳定，优先检查 RDK X3 的 /scan、/tf、/map 和 Nav2 参数；如果报警没有触发，则分别检查烟雾阈值、报警功能码、LED/蜂鸣器或蓝牙通知接口。",
    )
    image(doc, figs["layer"], "图2  仓储巡视小车分层架构图")
    placeholder(doc, "整车实物照片", "请补充仓储巡视小车正面、侧面和俯视照片，并标出 RDK X3、XMC7100、雷达、相机、烟雾传感器、蓝牙模块、电机、编码器和电源位置。")

    heading(doc, "1.2 应用领域", 2)
    p(
        doc,
        "作品主要面向仓储、实验室库房、教学实训场地和室内巡检原型验证。仓储场景中，库房通道狭窄、货架遮挡多、巡检点分散，人工巡查容易受到时间、视线和重复劳动影响。移动巡视小车可以在人工设定目标点或遥控模式下进入指定区域，采集底盘、姿态、环境和报警状态，并通过网页、蓝牙或声光方式把异常反馈给操作者。教学和竞赛场景中，该系统把嵌入式实时控制、串口协议、PID、ROS2、SLAM、导航和传感报警串成可观察的工程链路，便于展示从底层外设到上层应用的完整设计过程。",
    )

    heading(doc, "1.3 主要技术特点", 2)
    bullets(doc, [
        "分层实时架构：RDK X3 负责交互、桥接和导航，XMC7100 负责 10 ms 运动闭环和外设状态反馈。",
        "轻量可校验通信：UART 帧包含帧头、功能码、长度、载荷、校验和帧尾，便于从字节流中恢复边界。",
        "差速底盘闭环：上位机输出 Twist，下位机基于编码器反馈实现左右轮增量式 PID 调速。",
        "多源状态输入：系统已具备编码器、QMI8658 IMU、雷达、相机和状态帧链路，并将烟雾传感器纳入仓储异常输入。",
        "多通道报警输出：本地 LED/蜂鸣器接口、网页提示、日志记录和蓝牙通知构成分级告警通道。",
        "证据边界清楚：已实现内容、设计扩展和待补充实物证据分别标识，避免把参考项目功能误写为本作品成果。",
    ])

    heading(doc, "1.4 主要性能指标", 2)
    table(doc, ["类别", "指标", "当前值/依据"], [
        ["控制平台", "下位机", "XMC7100，ModusToolbox 工程，目标板 APP_KIT_XMC71_EVK_LITE_V1。"],
        ["计算平台", "上位机", "RDK X3，IP 192.168.0.106，Ubuntu 20.04，ROS2/TROS 环境。"],
        ["通信", "底盘串口", "/dev/ttyS3，115200 bit/s，8N1，0x55...0xBB 帧格式。"],
        ["控制", "底层周期", "SysTick 10 ms 触发 Motion_Control_10ms。"],
        ["反馈", "状态周期", "40 ms 上报轮速、IMU 和状态帧。"],
        ["运动学", "轮距", "0.165 m，用于 Twist 与左右轮速度换算。"],
        ["速度", "固件限幅", "SPD_MM_S_MAX = 1360 mm/s；RDK 底盘桥默认 max_speed_mm_s = 300。"],
        ["编码器", "计数与轮周", "ENCODER_CNT_PER_ROUND = 2340，WHEEL_CIRCUMFERENCE_CM = 21.36283。"],
        ["IMU", "器件与接口", "QMI8658，I2C 读取加速度与角速度，状态帧回传在线状态和错误码。"],
        ["报警", "烟雾/蓝牙", "纳入系统方案；型号、阈值、接线和程序截图待补充。"],
    ], widths=[1.0, 1.35, 4.0])

    heading(doc, "1.5 主要创新点", 2)
    bullets(doc, [
        "将仓储巡视任务拆分为移动底盘、导航桥接和报警感知三条链路，降低单点调试复杂度。",
        "在 XMC7100 工程中重构底盘控制器角色，完成通信、运动控制、IMU 与安全恢复逻辑。",
        "在 RDK X3 上构建 ROS2 桥接层，把自定义 UART 帧转换为 /cmd_vel、/odom、/imu 和 /tf 接口。",
        "把烟雾传感器和蓝牙模块写入多源报警设计，使移动机器人从“可运动”扩展到“可巡视、可提示异常”。",
        "以证据驱动的报告方式区分已实现功能和待补充证明，便于后续比赛答辩时补齐照片、代码和测试曲线。",
    ])

    heading(doc, "1.6 设计流程", 2)
    numbered(doc, [
        "根据仓储巡视需求确定移动、定位、感知、报警和人机交互五类功能。",
        "划分 RDK X3 与 XMC7100 的职责边界，确定上位 ROS2 与下位实时控制的分层架构。",
        "设计 UART 帧协议，覆盖速度命令、轮速反馈、IMU、状态、资源控制和 PID 参数。",
        "在 XMC7100 上完成外设初始化、编码器测速、PID 调速、PWM 输出、状态上报和报警接口设计。",
        "在 RDK X3 上整理网页遥控、底盘桥、雷达、SLAM、导航、地图保存和初始位姿设置脚本。",
        "规划烟雾阈值、蓝牙通知、本地声光报警和急停策略的融合验证。",
    ])
    image(doc, figs["fusion"], "图3  多源传感融合报警逻辑")

    heading(doc, "第二部分 系统组成及功能说明", 1)
    heading(doc, "2.1 整体介绍", 2)
    p(
        doc,
        "系统整体由“上位机交互与导航、串口协议适配、下位实时运动控制、传感采集与报警输出”四部分组成。RDK X3 上运行的 rdkx3_phone_uart_bridge.py 提供手机网页控制入口，默认发布 /cmd_vel；xmc7100_base_bridge.py 提供简化的 /cmd_vel 到 UART 控制；originbot_nav/xmc7100_base_odom_bridge.py 在发送运动帧的同时读取轮速与 IMU 反馈，发布 /odom、/imu 和 TF。XMC7100 侧固件接收来自 RDK X3 的二进制帧，完成目标速度设定，并通过编码器闭环驱动电机。烟雾传感器作为仓储环境异常输入接入下位机或报警接口，蓝牙模块作为近场通知或调试通道接入上位/下位通信系统，具体接线与程序截图在后续补充。",
    )
    image(doc, figs["rdk"], "图4  RDK X3 ROS2 桥接、导航与报警数据流")

    heading(doc, "2.2 硬件系统介绍", 2)
    heading(doc, "2.2.1 硬件整体介绍", 3)
    p(
        doc,
        "硬件系统包括 RDK X3 上位机、XMC7100 下位控制板、差速底盘、电机驱动、编码器、QMI8658 IMU、USB 激光雷达、相机、电源模块、烟雾传感器、蓝牙模块以及本地声光报警执行件。RDK X3 通过无线网络接入调试终端，并通过 /dev/ttyS3 与 XMC7100 交换控制和反馈数据；XMC7100 通过 TCPWM 输出 PWM 控制左右电机，通过 TCPWM QuadDec 获取左右编码器计数，通过 I2C 访问 QMI8658。雷达在 RDK X3 上表现为 /dev/ydlidar，现场扫描显示该链接指向 /dev/ttyUSB0；底盘串口使用 /dev/ttyS3。",
    )
    placeholder(doc, "硬件整体照片与接线图", "请补充全局照片，并用箭头标出 RDK X3、XMC7100、雷达、相机、烟雾传感器、蓝牙模块、左右电机、编码器、电源和 UART 三线连接。")

    heading(doc, "2.2.2 机械设计介绍", 3)
    p(
        doc,
        "机械结构采用两轮差速底盘。差速模型以左右轮线速度差产生角速度，软件中轮距参数为 0.165 m。该结构适合室内仓储低速巡视，因为运动控制可以分解为左右轮速度闭环，而上位机只需输出线速度和角速度。实际装配中应保证左右轮安装对称、雷达扫描面无明显遮挡、烟雾传感器采样口不被外壳阻挡、蓝牙天线不被金属件包围、控制板固定可靠、线束不干涉轮组运动。",
    )
    placeholder(doc, "机械结构局部图", "请补充电机与编码器安装、雷达安装高度、烟雾传感器安装位置、蓝牙模块安装位置、底盘俯视图或 CAD/手绘结构图。")

    heading(doc, "2.2.3 电路各模块介绍", 3)
    p(
        doc,
        "电路模块分为电源、主控、通信、执行、传感和报警六类。电源模块为 RDK X3、XMC7100、电机驱动和传感器供电；主控模块为 XMC7100；通信模块包括 RDK X3 ttyS3 与 XMC7100 Con_UART 的 3.3 V TTL 串口，以及用于近场报警或调试的蓝牙串口/无线模块；执行模块为左右电机 PWM 驱动；传感模块包括编码器输入、QMI8658 I2C、USB 激光雷达、相机和烟雾传感器；报警模块包括 LED、蜂鸣器和蓝牙通知。固件中的 LED 控制已接入 0x07 功能码，蜂鸣器函数目前保留接口，烟雾传感器与蓝牙模块需补充具体引脚、阈值和处理代码。",
    )
    placeholder(doc, "电路原理图/PCB 截图", "请补充 XMC7100 载板、UART TX/RX/GND、电机驱动 PWM、编码器 A/B 相、I2C IMU、烟雾传感器信号脚、蓝牙模块串口脚和蜂鸣器/LED 驱动电路的 SCH 或 PCB 标注图。")

    heading(doc, "2.3 软件系统介绍", 2)
    heading(doc, "2.3.1 软件整体介绍", 3)
    p(
        doc,
        "软件由 XMC7100 固件、RDK X3 桥接脚本、导航配置和报警扩展逻辑四组内容构成。XMC7100 固件的主线为 main.c：系统初始化后启动 10 ms SysTick，主循环持续处理 UART 命令、串口事件和周期控制任务。protocol.c 通过状态机接收帧并分发运动、资源控制和 PID 参数；app_motion_control.c 负责编码器测速、目标速度设置、PID 调用和轮速反馈；pid.c 实现增量式 PID 与限幅；imu.c 负责 QMI8658 初始化、数据读取和诊断；Con_uart.c 处理 UART 中断、FIFO 和异常恢复。RDK X3 侧的 originbot_nav 目录保存 ROS 环境、底盘、雷达、SLAM、导航、地图保存和初始位姿设置脚本。报警扩展逻辑建议在现有状态帧和资源控制帧基础上增加烟雾阈值、蓝牙通知和本地声光报警状态。",
    )
    table(doc, ["模块", "文件/目录", "输入", "输出"], [
        ["主循环调度", "main.c", "SysTick、UART 标志", "10 ms 控制、40 ms 反馈"],
        ["协议解析", "protocol.c/h", "UART 字节流", "运动命令、资源控制、PID 更新"],
        ["运动控制", "app_motion_control.c/h", "目标轮速、编码器计数", "PWM 命令、轮速反馈帧"],
        ["PID", "pid.c/h", "设定速度、反馈速度", "左右轮 PWM 调整量"],
        ["IMU", "imu.c/h", "QMI8658 寄存器数据", "加速度、角速度、诊断状态"],
        ["串口与异常", "Con_uart.c/h", "UART FIFO/错误标志", "接收字节、急停恢复"],
        ["RDK 底盘桥", "xmc7100_base_odom_bridge.py", "/cmd_vel、UART 反馈", "运动帧、/odom、/imu、/tf"],
        ["导航脚本", "originbot_nav/*.sh", "地图、参数、雷达", "/scan、/map、Nav2 导航流程"],
        ["报警扩展", "待补充烟雾/蓝牙代码", "烟雾阈值、通信状态、人工确认", "本地报警、网页/蓝牙通知"],
    ], widths=[1.15, 1.75, 1.65, 1.8])

    heading(doc, "2.3.2 软件各模块介绍", 3)
    p(
        doc,
        "XMC7100 固件流程强调确定性。初始化阶段配置 PWM、编码器、I2C、UART 和 IMU；运行阶段每 10 ms 更新编码器速度并执行 PID；每 40 ms 上报轮速、加速度、角速度、角度占位和状态帧。运动控制采用增量式 PID，默认参数 Kp=0.8、Ki=0.002、Kd=1.0，输出限幅由 MOTOR_MAX_PULSE 限制。编码器速度换算使用轮周长 21.36283 cm 和减速后每圈 2340 计数。通信或 DMA 异常触发 Motion_Emergency_Stop 并清理接收缓存，这为报警系统中的安全停机提供了基础。",
    )
    p(
        doc,
        "RDK X3 底盘桥负责把 ROS2 速度语义翻译成下位机可执行的左右轮速度。对于差速底盘，若线速度为 v、角速度为 w、轮距为 L，则左轮速度为 v - wL/2，右轮速度为 v + wL/2；脚本再将 m/s 转为 mm/s，并按方向字节和低/高字节幅值编码。反馈方向相反：脚本从 0x02 轮速帧恢复左右轮速度，计算线速度、角速度并积分得到 x、y、theta，同时发布 /odom 与 TF；从 0x03 和 0x04 帧恢复 IMU 加速度与角速度，并发布 /imu。报警扩展可在此基础上把烟雾状态、通信异常和蓝牙通知统一写入日志或网页界面。",
    )
    image(doc, figs["firmware"], "图5  XMC7100 固件控制与报警调度流程")
    placeholder(doc, "关键代码截图", "建议补充 main.c 主循环、protocol.c 状态机、app_motion_control.c、pid.c、imu.c、Con_uart.c、xmc7100_base_odom_bridge.py，以及烟雾传感器和蓝牙模块处理代码截图。")

    heading(doc, "2.4 通信协议与数据接口", 2)
    p(
        doc,
        "通信协议采用轻量二进制帧结构。帧头为 0x55，帧尾为 0xBB，校验为载荷字节和的低 8 位。接收端先利用帧头定位，再检查功能码、长度、帧尾和校验，从而降低串口噪声或丢字节造成误动作的概率。当前项目已实现速度命令、轮速反馈、IMU、状态反馈、LED/蜂鸣器资源控制和 PID 参数更新等功能码。烟雾传感器与蓝牙模块可在后续实现中复用 0x06 状态帧的扩展字段，或新增报警功能码；本文不虚构具体功能码，以后续源码为准。",
    )
    image(doc, figs["protocol"], "图6  UART 帧结构与功能码")
    table(doc, ["方向", "功能码", "含义", "当前实现/扩展状态"], [
        ["RDK -> XMC", "0x01", "轮速命令", "left_dir,left_l,left_h,right_dir,right_l,right_h。"],
        ["RDK -> XMC", "0x07", "LED/蜂鸣器/IMU 校准", "LED 已接入，蜂鸣器接口保留，IMU 可重新初始化。"],
        ["RDK -> XMC", "0x08/0x09", "左右 PID 参数", "Kp、Ki、Kd 以参数值乘 1000 的整数传输。"],
        ["XMC -> RDK", "0x02", "轮速反馈", "用于 RDK X3 计算 /odom。"],
        ["XMC -> RDK", "0x03", "加速度", "低/高字节组成三轴 int16。"],
        ["XMC -> RDK", "0x04", "陀螺仪", "低/高字节组成三轴 int16。"],
        ["XMC -> RDK", "0x05", "角度占位", "当前发送 0，不作为可信姿态来源。"],
        ["XMC -> RDK", "0x06", "状态反馈", "电池默认值、IMU 在线状态、地址、WHO_AM_I、错误码。"],
        ["扩展", "待定", "烟雾/蓝牙报警", "需补充传感器型号、阈值、功能码和测试截图。"],
    ], widths=[0.95, 0.85, 1.45, 3.05])

    heading(doc, "第三部分 完成情况及性能参数", 1)
    heading(doc, "3.1 整体完成情况", 2)
    p(
        doc,
        "当前工程已经完成了从 XMC7100 固件到 RDK X3 上位机桥接的主体链路。固件层具备 UART 接收、命令解析、编码器速度计算、PID 闭环、PWM 输出、IMU 读取和状态反馈能力；RDK X3 层具备网页遥控、/cmd_vel 转串口、串口反馈转 /odom 和 /imu、雷达启动、SLAM、导航和地图保存脚本。远端扫描确认 RDK X3 当前无线地址为 192.168.0.106，/dev/ttyS3 为底盘串口，/dev/ydlidar 指向 /dev/ttyUSB0，当前没有桥接服务自启动，运行方式更接近实验时手动分终端启动。烟雾传感器与蓝牙模块已经按本次项目名称和用户要求纳入论文系统方案，但需要后续补充实物接线、程序截图和报警测试结果。",
    )
    placeholder(doc, "整机仓储巡视场景照片", "请补充小车在货架、库房通道或模拟仓储区域内运行的照片。")
    placeholder(doc, "烟雾传感器与蓝牙模块实物照片", "请补充传感器型号、接线位置、蓝牙模块安装位置和与 XMC7100/RDK X3 的连接方式。")

    heading(doc, "3.2 工程成果", 2)
    heading(doc, "3.2.1 机械成果", 3)
    p(
        doc,
        "机械成果为差速移动小车底盘。本文依据软件参数描述机械模型：左右轮构成差速驱动，轮距按 0.165 m 建模，编码器提供轮速闭环所需反馈。仓储巡视应用中，小车需要在低速下保持稳定，并为雷达、相机、烟雾传感器和蓝牙模块留出不遮挡的安装位置。由于尚未提供实物照片和 CAD 图，本节不对材料、尺寸、支架结构作超出证据的扩展描述。",
    )
    placeholder(doc, "机械成果照片", "请补充底盘俯视、侧视、轮组、电机、编码器、雷达、烟雾传感器和蓝牙模块固定方式照片。")

    heading(doc, "3.2.2 电路成果", 3)
    p(
        doc,
        "电路成果体现在 XMC7100 与外设的接口已经被固件调用。PWM 通道用于左右电机方向与占空比控制；QuadDec 计数器用于编码器测速；SCB I2C 用于 QMI8658；SCB UART 用于 RDK X3 通信。串口异常、DMA 异常或 UART 帧错误会触发 Motion_Emergency_Stop 并清理接收缓存，说明固件不仅考虑了正常通信，也考虑了错误恢复路径。烟雾传感器建议接入 ADC 或数字 GPIO，蓝牙模块建议以 UART 或上位机无线接口接入，具体方案以实物连线和补充代码为准。",
    )
    placeholder(doc, "电路成果截图", "请补充 XMC7100 载板、RDK X3 串口连接、电机驱动、电源模块、烟雾传感器、蓝牙模块、逻辑分析仪或示波器波形。")

    heading(doc, "3.2.3 软件成果", 3)
    p(
        doc,
        "软件成果以代码模块和运行脚本为主。XMC7100 工程已经形成清晰的 C 模块边界；RDK X3 端已形成 originbot_nav 运行目录，包含 ros_env.sh、run_base.sh、run_lidar.sh、run_slam.sh、run_nav.sh、save_map.sh、set_initial_pose.sh、hobot_nav2_xmc.yaml、ydlidar_xmc.yaml 和地图文件。手机遥控脚本提供网页按钮和 API，适合底盘调试；底盘里程计桥适合接入 SLAM 和导航。报警扩展软件需要在现有状态帧和网页服务中补充烟雾阈值、报警等级、蓝牙通知和人工确认逻辑。",
    )
    placeholder(doc, "软件界面截图", "请补充手机网页控制界面、ROS2 topic list、RViz 建图、Nav2 目标点导航、烟雾报警页面或蓝牙通知截图。")

    heading(doc, "3.3 特性成果", 2)
    table(doc, ["成果项", "证据来源", "当前状态", "待补充证据"], [
        ["网页遥控", "rdkx3_phone_uart_bridge.py", "已实现前进、后退、左右转、停止和速度滑条", "手机界面截图/视频帧。"],
        ["底盘闭环", "app_motion_control.c、pid.c", "已实现编码器测速、PID 调速和 PWM 输出", "速度阶跃曲线。"],
        ["通信协议", "protocol.c、RDK 桥接脚本", "已实现双向帧和校验", "串口抓包截图。"],
        ["里程计", "xmc7100_base_odom_bridge.py", "已实现轮速积分与 /odom 发布", "ros2 topic echo /odom 截图。"],
        ["IMU", "imu.c、底盘桥脚本", "已实现 QMI8658 读取与 /imu 发布", "IMU 原始值/话题截图。"],
        ["SLAM", "run_slam.sh、地图文件", "已有脚本和地图保存流程", "RViz 地图截图。"],
        ["导航", "run_nav.sh、Nav2 参数", "已有导航启动参数", "目标点导航测试记录。"],
        ["烟雾报警", "用户指定项目功能", "已写入系统方案，需补充实现证据", "型号、接线、阈值、报警触发截图。"],
        ["蓝牙通知", "用户指定项目功能", "已写入系统方案，需补充实现证据", "模块型号、通信截图、手机接收截图。"],
    ], widths=[1.1, 1.65, 2.1, 1.5])

    heading(doc, "3.4 参数与测试结果说明", 2)
    p(
        doc,
        "本文不虚构现场测试结果。已可从代码确认的参数包括：10 ms 运动控制周期、40 ms 状态反馈周期、115200 bit/s 串口、0.165 m 轮距、2340 编码器计数/轮、21.36283 cm 轮周长、1360 mm/s 固件速度限幅、300 mm/s RDK 底盘桥默认速度限幅、约 25 Hz 里程计发布频率。现场测试完成后，建议补充直线行驶误差、原地旋转误差、通信丢帧率、急停响应、烟雾报警响应时间、蓝牙通知延迟、建图完整性和目标点到达误差。",
    )
    table(doc, ["测试项目", "推荐方法", "记录字段"], [
        ["通信可靠性", "连续发送运动帧并记录解析成功/失败", "帧数、错误帧、恢复次数、急停次数。"],
        ["直线行驶", "设定固定速度行驶 1 m 或 2 m", "距离误差、横向偏差、平均速度。"],
        ["原地旋转", "设定固定角速度旋转 90°/180°/360°", "角度误差、超调、稳定时间。"],
        ["里程计", "对比实测轨迹与 /odom 积分轨迹", "x/y/theta 偏差。"],
        ["SLAM", "绕仓储模拟环境完成闭环建图", "地图截图、闭环重合度、TF 连续性。"],
        ["导航", "设置多个目标点", "到达误差、失败原因、避障表现。"],
        ["烟雾报警", "使用安全可控烟雾源或模拟电平触发", "阈值、响应时间、误报/漏报、恢复时间。"],
        ["蓝牙通知", "触发报警后记录手机或调试端接收", "连接状态、延迟、接收内容、断连恢复。"],
    ], widths=[1.2, 2.65, 2.45])
    image(doc, figs["validation"], "图7  验证计划与待补充证据")
    placeholder(doc, "测试照片与曲线", "请补充速度曲线、里程计轨迹、地图截图、导航目标点到达截图、烟雾报警触发截图、蓝牙通知截图或测试表格。")

    heading(doc, "第四部分 总结", 1)
    heading(doc, "4.1 可扩展之处", 2)
    p(
        doc,
        "后续扩展应围绕证据链补强和仓储场景落地展开。第一，建立轮径、轮距、编码器符号和 PID 参数的标定流程，使 /odom 与实测轨迹更一致。第二，补充烟雾传感器型号、量程、阈值、安装位置和抗误报策略，避免把环境干扰误判为火情。第三，将蓝牙通知与网页报警、日志记录统一，形成报警触发、确认、恢复和追溯的闭环。第四，在 RDK X3 上增加自动启动与日志系统，使 run_base、run_lidar、run_slam、run_nav 的实验流程更稳定。第五，若后续有可靠数据，可引入 EKF 或其他状态估计节点融合轮速与 IMU，但这应建立在当前单源里程计已经标定的基础上。",
    )

    heading(doc, "4.2 心得体会", 2)
    p(
        doc,
        "本作品的研发过程说明，仓储巡视小车并不是简单地把 MCU、电机、传感器和上位机拼在一起，而是要为每一层建立清楚的职责边界。XMC7100 适合处理毫秒级外设和闭环控制，RDK X3 适合处理 ROS2 图、传感器驱动、网页服务和导航算法，烟雾传感器与蓝牙模块则让系统从单纯移动平台走向安全巡视平台。两端通过 UART 协议连接后，调试路径变得清晰：如果电机不动，先看下位机 PWM 与编码器；如果 /odom 不连续，先看 0x02 轮速反馈；如果导航失败，再看 /scan、/tf、/map 和 Nav2 参数；如果报警异常，则检查烟雾采样、阈值、功能码、本地声光输出和蓝牙通知链路。",
    )
    p(
        doc,
        "工程写作同样需要边界意识。本文把“项目已实现内容”“用户要求纳入的报警扩展”“参考资料背景”和“待补充证据”分开表达：已实现内容来自 XMC7100 源码和 RDK X3 目录结构；烟雾传感器和蓝牙模块作为项目名称中的多源报警能力写入系统，但保留型号、接线、代码和测试截图补充位；参考资料只用于说明技术背景。这样的写法不靠堆叠功能取胜，而是让评审能够看清哪些能力已经由工程证明，哪些能力仍需现场图片和测试记录支撑。",
    )

    heading(doc, "4.3 作者声明与数据可用性", 2)
    p(
        doc,
        "本文所述功能以当前工作区 XMC7100 工程和已扫描的 RDK X3 上位机结构为主要依据。OriginBot 与 XMC7100 载板公开资料仅作为知识背景和接口理解补充，不把参考项目未在本作品中实现的功能写入成果。本文未包含学校名称、指导教师等信息。本文使用 AI 辅助进行结构组织、语言整理、流程图生成和参考文献排版，所有技术事实均由项目源码、RDK X3 现场结构和用户提供资料约束。项目数据与代码位于本地工作区；现场照片、烟雾/蓝牙接线图、关键代码截图和测试曲线需由作者后续补充。",
    )

    heading(doc, "第五部分 参考文献", 1)
    for idx, ref in enumerate(references(), 1):
        para = doc.add_paragraph()
        para.paragraph_format.left_indent = Cm(0.68)
        para.paragraph_format.first_line_indent = Cm(-0.68)
        run = para.add_run(f"[{idx}] {ref}")
        base.set_east_asian_font(run, "宋体")
        run.font.size = Pt(10.5)

    doc.save(DOCX_ASCII)
    copy_template_headers_all(DOCX_ASCII)
    return DOCX_ASCII


if __name__ == "__main__":
    print(build_doc())
