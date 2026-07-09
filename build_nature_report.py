from __future__ import annotations

from pathlib import Path
from typing import Iterable
from zipfile import ZIP_DEFLATED, ZipFile

from PIL import Image, ImageDraw
from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_ALIGN_VERTICAL, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Inches, Pt, RGBColor

import build_report as base


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "paper_output"
FIG = OUT / "nature_figures"
OUT.mkdir(exist_ok=True)
FIG.mkdir(exist_ok=True)

TEMPLATE = ROOT / "contest_template.docx"
DOCX_ASCII = OUT / "nature_style_report_new.docx"
TITLE = "基于 XMC7100 与 RDK X3 的差速移动机器人控制与导航系统设计"


def save_fig(img: Image.Image, name: str) -> Path:
    path = FIG / name
    img.save(path, "PNG")
    return path


def make_nature_figures() -> dict[str, Path]:
    figs: dict[str, Path] = {}
    title_font = base.get_font(34)
    note_font = base.get_font(21)

    img = Image.new("RGB", (1700, 980), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "作品论证链与系统边界", fill="#111827", font=title_font)
    items = [
        (70, 170, 360, 310, "需求\n教学与室内移动机器人\n需要可复现底盘平台"),
        (430, 170, 720, 310, "瓶颈\n上层算法与底层实时控制\n耦合后难调试"),
        (790, 170, 1080, 310, "方案\nRDK X3 负责 ROS2\nXMC7100 负责实时控制"),
        (1150, 170, 1440, 310, "证据\n代码实现了命令、反馈、\n里程计与导航脚本"),
        (790, 520, 1080, 660, "边界\n无实测数据处留补充位\n不写参考项目未实现功能"),
        (430, 520, 720, 660, "复用\n协议轻量、模块独立\n便于迁移与教学"),
    ]
    for x1, y1, x2, y2, txt in items:
        base.draw_box(d, (x1, y1, x2, y2), txt, fill="#F8FAFC", outline="#2563EB", font_size=23)
    for i in range(3):
        base.draw_arrow(d, (items[i][2], 240), (items[i + 1][0], 240), "#1F2937")
    base.draw_arrow(d, (1295, 310), (935, 520), "#1F2937")
    base.draw_arrow(d, (790, 590), (720, 590), "#1F2937")
    d.text((70, 780), "一句话论点：本作品通过“RDK X3 上位机 + XMC7100 下位实时控制器”的分层架构，把网页遥控、ROS2 导航、UART 协议、轮速闭环和状态反馈连接为可调试的移动机器人系统。", fill="#1F2937", font=note_font)
    figs["argument"] = save_fig(img, "fig01_argument_boundary.png")

    img = Image.new("RGB", (1700, 980), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "软硬件分层架构", fill="#111827", font=title_font)
    layers = [
        (150, 130, 1550, 240, "交互与任务层：手机网页控制、键盘/手柄遥控、Nav2 目标点导航"),
        (150, 280, 1550, 390, "ROS2 中间层：/cmd_vel、/odom、/imu、/scan、/tf、/map"),
        (150, 430, 1550, 540, "通信适配层：UART 115200 bit/s，0x55 ... checksum ... 0xBB 帧"),
        (150, 580, 1550, 690, "实时控制层：XMC7100 10 ms 控制周期、编码器测速、增量式 PID、PWM 输出"),
        (150, 730, 1550, 840, "执行与感知层：左右轮电机、编码器、QMI8658 IMU、激光雷达、相机"),
    ]
    colors = ["#E0F2FE", "#DBEAFE", "#EDE9FE", "#DCFCE7", "#FEF3C7"]
    for idx, (x1, y1, x2, y2, txt) in enumerate(layers):
        base.draw_box(d, (x1, y1, x2, y2), txt, fill=colors[idx], outline="#334155", font_size=25)
        if idx < len(layers) - 1:
            base.draw_arrow(d, (850, y2), (850, layers[idx + 1][1]), "#334155")
    figs["layer"] = save_fig(img, "fig02_layer_architecture.png")

    img = Image.new("RGB", (1900, 720), "white")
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
        base.draw_box(d, (x, 220, x + w, 370), text, fill=fill, outline="#475569", font_size=25)
        x += w + 14
    lines = [
        "RDK -> XMC7100：0x01 轮速命令，0x07 LED/蜂鸣器/IMU 校准，0x08/0x09 左右 PID 参数。",
        "XMC7100 -> RDK：0x02 轮速反馈，0x03 加速度，0x04 陀螺仪，0x05 角度占位，0x06 状态反馈。",
        "速度载荷采用方向字节 + 低/高字节幅值：0x00 表示反向，非零表示正向，单位为 mm/s。",
    ]
    for i, line in enumerate(lines):
        d.text((92, 455 + i * 42), line, fill="#1F2937", font=note_font)
    figs["protocol"] = save_fig(img, "fig03_uart_protocol.png")

    img = Image.new("RGB", (1700, 1120), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "XMC7100 固件控制流程", fill="#111827", font=title_font)
    steps = [
        (640, 110, 1060, 210, "平台初始化\ncycfg、PWM、编码器、I2C、UART"),
        (640, 270, 1060, 370, "PID 初始化\nKp=0.8, Ki=0.002, Kd=1.0"),
        (640, 430, 1060, 530, "SysTick 10 ms\n产生控制调度标志"),
        (160, 680, 520, 820, "UART 接收状态机\n帧头、功能码、长度、校验、帧尾"),
        (670, 680, 1030, 820, "运动闭环\n编码器差分测速 + PID + PWM"),
        (1180, 680, 1540, 820, "40 ms 状态上报\n轮速、IMU、状态帧"),
        (670, 930, 1030, 1030, "异常恢复\n通信错误触发急停与缓存清理"),
    ]
    for x1, y1, x2, y2, txt in steps:
        base.draw_box(d, (x1, y1, x2, y2), txt, fill="#F8FAFC", outline="#0F766E", font_size=23)
    base.draw_arrow(d, (850, 210), (850, 270), "#0F172A")
    base.draw_arrow(d, (850, 370), (850, 430), "#0F172A")
    base.draw_arrow(d, (850, 530), (340, 680), "#0F172A")
    base.draw_arrow(d, (850, 530), (850, 680), "#0F172A")
    base.draw_arrow(d, (850, 530), (1360, 680), "#0F172A")
    base.draw_arrow(d, (850, 820), (850, 930), "#0F172A")
    d.text((160, 870), "输入：上位机轮速/PID/资源控制帧", fill="#374151", font=note_font)
    d.text((1130, 870), "输出：0x02/0x03/0x04/0x06 反馈帧", fill="#374151", font=note_font)
    figs["firmware"] = save_fig(img, "fig04_xmc_firmware_flow.png")

    img = Image.new("RGB", (1700, 980), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "RDK X3 ROS2 桥接与导航数据流", fill="#111827", font=title_font)
    boxes = [
        (80, 160, 370, 280, "网页遥控\nHTTP 8000"),
        (80, 410, 370, 530, "Nav2/手柄/键盘\n/cmd_vel"),
        (530, 270, 900, 430, "底盘桥\nTwist -> 左右轮速度\nUART -> Odom/IMU"),
        (1060, 160, 1380, 280, "XMC7100\n实时运动控制"),
        (1060, 410, 1380, 530, "状态发布\n/odom /imu /tf"),
        (530, 660, 900, 800, "激光雷达与相机\n/scan /image_raw"),
        (1060, 660, 1380, 800, "SLAM 与导航\n/map / path / goal"),
    ]
    for x1, y1, x2, y2, txt in boxes:
        base.draw_box(d, (x1, y1, x2, y2), txt, fill="#F7FAFC", outline="#7C3AED", font_size=23)
    base.draw_arrow(d, (370, 220), (530, 310), "#312E81")
    base.draw_arrow(d, (370, 470), (530, 390), "#312E81")
    base.draw_arrow(d, (900, 350), (1060, 220), "#312E81")
    base.draw_arrow(d, (1060, 470), (900, 390), "#312E81")
    base.draw_arrow(d, (900, 730), (1060, 730), "#312E81")
    base.draw_arrow(d, (1220, 660), (1220, 530), "#312E81")
    d.text((915, 296), "UART /dev/ttyS3", fill="#374151", font=note_font)
    d.text((912, 472), "反馈解析与积分", fill="#374151", font=note_font)
    figs["rdk"] = save_fig(img, "fig05_rdk_ros2_flow.png")

    img = Image.new("RGB", (1700, 920), "white")
    d = ImageDraw.Draw(img)
    d.text((60, 36), "验证计划与待补充证据", fill="#111827", font=title_font)
    tests = [
        (120, 170, 430, 300, "通信验证\n帧收发、校验错误、急停"),
        (520, 170, 830, 300, "运动验证\n直线、转向、速度阶跃"),
        (920, 170, 1230, 300, "状态验证\n/odom、/imu、/tf 连续性"),
        (1320, 170, 1630, 300, "导航验证\n建图、保存地图、目标点"),
        (320, 520, 610, 650, "待补充\n实物照片"),
        (705, 520, 995, 650, "待补充\n代码截图"),
        (1090, 520, 1380, 650, "待补充\n测试曲线/表格"),
    ]
    for x1, y1, x2, y2, txt in tests:
        fill = "#ECFDF5" if y1 < 400 else "#FFF7ED"
        outline = "#059669" if y1 < 400 else "#EA580C"
        base.draw_box(d, (x1, y1, x2, y2), txt, fill=fill, outline=outline, font_size=24)
    for i in range(3):
        base.draw_arrow(d, (tests[i][2], 235), (tests[i + 1][0], 235), "#064E3B")
    d.text((160, 760), "说明：已实现功能以源码和 RDK X3 结构为证据；未形成现场量化数据的项目在正文中以黄色占位框标出，等待补充照片、截图或测试记录。", fill="#1F2937", font=note_font)
    figs["validation"] = save_fig(img, "fig06_validation_plan.png")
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
        "武汉精锋微控科技有限公司. 芯启_XMC7100主板设计资料仓库[EB/OL]. https://gitee.com/ps-micro/infineon_xmc7100_carrier_board，访问日期：2026-07-09.",
        "胡春旭. ROS机器人开发实践[M]. 北京：机械工业出版社，2018.",
        "蔡自兴. 机器人学[M]. 北京：清华大学出版社，2009.",
        "王耀南, 孙炜. 机器人智能控制工程[M]. 北京：科学出版社，2004.",
        "谭民, 王硕. 机器人技术研究进展[J]. 自动化学报，2013.",
        "Infineon Technologies. XMC7000 MCU GPIO pins code example and ModusToolbox documentation[EB/OL]. https://github.com/Infineon/mtb-example-pdl-xmc7000-gpio-pins，访问日期：2026-07-09.",
        "Macenski S, Foote T, Gerkey B, et al. Robot Operating System 2: Design, architecture, and uses in the wild[J/OL]. Science Robotics, 2022.",
        "Macenski S, Martín F, White R, et al. The Marathon 2: A navigation system[C/OL]. 2020.",
        "Hess W, Kohler D, Rapp H, Andor D. Real-time loop closure in 2D LIDAR SLAM[C]. IEEE ICRA, 2016.",
        "Durrant-Whyte H, Bailey T. Simultaneous localization and mapping: Part I[J]. IEEE Robotics & Automation Magazine, 2006.",
    ]


def build_doc() -> Path:
    figs = make_nature_figures()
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
    p(doc, "（不要出现任何涉及学校名称和指导老师等内容）", align=WD_ALIGN_PARAGRAPH.CENTER)

    heading(doc, "摘要", 2)
    p(doc, "室内移动机器人教学与应用验证通常需要同时满足两类要求：一方面，底盘控制必须具有确定的实时性和安全边界；另一方面，上层算法需要接入 ROS2、SLAM、导航和人机交互等开放生态。本作品围绕这一矛盾，设计并实现了一套基于 XMC7100 与 RDK X3 的差速移动机器人控制与导航系统。系统以 XMC7100 作为下位实时控制器，完成 UART 协议解析、编码器测速、增量式 PID 轮速闭环、PWM 电机驱动、QMI8658 IMU 读取和周期状态反馈；以 RDK X3 作为上位计算平台，完成手机网页遥控、/cmd_vel 指令转发、UART 反馈解析、/odom 与 /imu 发布、TF 维护以及激光雷达 SLAM 和 Nav2 导航脚本组织。两端通过 115200 bit/s 串口和 0x55...0xBB 帧格式连接，形成“网页/导航指令 - ROS2 主题 - 串口协议 - 下位机闭环 - 里程计/IMU 反馈”的完整链路。本文依据当前 XMC7100 本地工程和已扫描的 RDK X3 项目结构，详细说明系统架构、硬件组成、软件模块、通信协议、控制流程和验证计划；对于尚未提供的实物照片、PCB 截图、关键代码截图和量化测试曲线，文中保留了明确补充位置。作品的核心价值在于将高层机器人应用与底层实时运动控制解耦，使小车既可用于手机遥控和底盘调试，也可作为 ROS2 建图导航实验平台。")
    p(doc, "关键词：XMC7100；RDK X3；ROS2；差速移动机器人；UART 通信；PID 控制；SLAM；Nav2")

    heading(doc, "术语与论证边界", 1)
    table(doc, ["规范术语", "本文含义", "边界说明"], [
        ["RDK X3 上位机", "运行 Ubuntu/ROS2/TROS、网页遥控和导航脚本的计算平台", "只写已扫描到的脚本、目录、话题与设备，不扩展为参考网站中的其他功能。"],
        ["XMC7100 下位机", "运行本项目 C 固件的实时运动控制器", "功能依据 main.c、protocol.c、app_motion_control.c、pid.c、imu.c、Con_uart.c 等源码。"],
        ["UART 帧协议", "0x55 帧头、功能码、长度、载荷、校验、0xBB 帧尾组成的二进制协议", "参考 OriginBot 协议形式，但本文描述的是本项目实际实现。"],
        ["SLAM/导航", "RDK X3 侧已有 run_slam.sh、run_nav.sh、地图和参数配置", "缺少现场量化结果处只写验证计划并留补充位。"],
    ], widths=[1.5, 2.6, 2.2])
    image(doc, figs["argument"], "图1  作品论证链与系统边界")

    heading(doc, "第一部分  作品概述", 1)
    heading(doc, "1.1 功能与特性", 2)
    p(doc, "本作品实现的是一套软硬件协同的差速移动机器人系统，而不是单一的电机控制例程。系统的指令入口包括手机网页遥控、ROS2 /cmd_vel 主题和导航栈输出；执行出口为 XMC7100 控制的左右轮 PWM；状态回路则由编码器轮速、IMU 原始数据、里程计、TF 和状态帧构成。相比将所有逻辑集中在 Linux 端或 MCU 端的方案，本作品把实时性要求高的运动控制下沉到 XMC7100，把任务组织、可视化、SLAM 与导航留在 RDK X3，使系统在调试时可以分层定位问题。")
    p(doc, "从当前代码和 RDK X3 项目结构看，系统已具备以下功能：手机浏览器访问 RDK X3 后可发送前进、后退、左转、右转和停止命令；RDK X3 的底盘桥可以订阅 /cmd_vel 并将 Twist 消息转换为左右轮速度；XMC7100 固件能够解析轮速命令并执行 PID 调速；下位机可周期性回传轮速、加速度、角速度和状态信息；RDK X3 可基于反馈发布 /odom、/imu 与 TF；originbot_nav 目录中已包含底盘、雷达、SLAM、导航、地图保存和初始位姿设置脚本。")
    image(doc, figs["layer"], "图2  软硬件分层架构图")
    placeholder(doc, "整车全局实物照片", "建议补充正面和斜 45° 照片，标出 RDK X3、XMC7100、雷达、电机、电池和线束位置。")

    heading(doc, "1.2 应用领域", 2)
    p(doc, "作品主要面向嵌入式系统课程、机器人操作系统课程、移动机器人导航实验和应用赛道作品展示。对于教学场景，它能够把 MCU 外设、串口协议、PID 控制、ROS2 主题、SLAM 建图和导航流程串成一个可观察的工程对象；对于竞赛或原型验证场景，它提供了可替换的底盘控制层和可扩展的上位机算法层。由于系统保留了标准 ROS2 接口，后续可以在不改动下位机核心闭环的前提下接入键盘遥控、手柄遥控、路径规划、地图保存和 RViz 可视化。")

    heading(doc, "1.3 主要技术特点", 2)
    bullets(doc, [
        "分层实时架构：RDK X3 承担计算与 ROS2 图，XMC7100 承担 10 ms 运动闭环。",
        "轻量可校验通信：UART 帧包含帧头、长度、校验和帧尾，便于从字节流中恢复边界。",
        "差速运动模型闭环：上位机将 Twist 转换为左右轮速度，下位机基于编码器反馈调速。",
        "周期状态反馈：轮速、IMU 和状态帧支撑 /odom、/imu、/tf 的发布。",
        "故障边界明确：串口错误触发急停，上位机桥接节点包含无命令超时停车逻辑。",
    ])

    heading(doc, "1.4 主要性能指标", 2)
    table(doc, ["类别", "指标", "当前值/依据"], [
        ["控制平台", "下位机", "XMC7100，ModusToolbox 工程，目标 APP_KIT_XMC71_EVK_LITE_V1。"],
        ["计算平台", "上位机", "RDK X3，IP 192.168.0.106，Ubuntu 20.04，ROS2/TROS 环境。"],
        ["通信", "串口参数", "/dev/ttyS3，115200 bit/s，8N1，3.3 V TTL。"],
        ["控制", "底层周期", "SysTick 10 ms 触发 Motion_Control_10ms。"],
        ["反馈", "上报周期", "40 ms 上报轮速、IMU 和状态帧。"],
        ["运动学", "轮距", "0.165 m，用于 Twist 与左右轮速度换算。"],
        ["速度", "固件限幅", "SPD_MM_S_MAX = 1360 mm/s；导航桥默认 max_speed_mm_s = 300。"],
        ["传感", "IMU", "QMI8658，I2C 读取加速度与角速度，状态帧回传在线状态和错误码。"],
    ], widths=[1.0, 1.35, 4.0])

    heading(doc, "1.5 主要创新点", 2)
    bullets(doc, [
        "将原底盘控制器角色迁移到 XMC7100 工程中，重新实现通信、运动控制、IMU 和安全恢复逻辑。",
        "在 RDK X3 上构建 ROS2 桥接层，把自定义 UART 帧转换为 /cmd_vel、/odom、/imu 和 /tf 接口。",
        "同时提供网页遥控和导航栈入口，使系统兼顾调试便利性与自主导航实验能力。",
        "把已实现功能、参考资料和待补充证据分开表述，避免将参考项目能力误写为本作品成果。",
    ])

    heading(doc, "1.6 设计流程", 2)
    numbered(doc, [
        "根据小车功能需求确定 RDK X3 与 XMC7100 的职责边界。",
        "设计并实现 UART 帧协议，覆盖速度命令、轮速反馈、IMU、状态和 PID 参数。",
        "在 XMC7100 上完成外设初始化、编码器测速、PID 调速、PWM 输出和状态上报。",
        "在 RDK X3 上实现网页遥控、底盘桥、雷达、SLAM、导航和地图保存脚本。",
        "按照 /cmd_vel、/odom、/imu、/scan、/tf、/map 的关系验证 ROS2 数据链路。",
    ])
    image(doc, figs["validation"], "图3  验证计划与待补充证据")

    heading(doc, "第二部分  系统组成及功能说明", 1)
    heading(doc, "2.1 整体介绍", 2)
    p(doc, "系统整体由“上位机交互与导航、串口协议适配、下位实时运动控制、执行与传感反馈”四部分组成。RDK X3 上运行的 rdkx3_phone_uart_bridge.py 提供手机网页控制入口，默认发布 /cmd_vel；xmc7100_base_bridge.py 提供简化的 /cmd_vel 到 UART 控制；originbot_nav/xmc7100_base_odom_bridge.py 则在发送运动帧的同时读取轮速与 IMU 反馈，发布 /odom、/imu 和 TF。XMC7100 侧固件接收来自 RDK X3 的二进制帧，完成目标速度设定，并通过编码器闭环驱动电机。")
    p(doc, "该结构的关键在于数据方向清晰：指令自网页、遥控器或导航栈进入 /cmd_vel，再经 RDK X3 转为 UART 轮速帧；反馈自 XMC7100 经 UART 回到 RDK X3，再转换为 ROS2 可消费的状态主题。由此，上位机算法不需要直接理解 PWM、编码器计数和 IMU 寄存器，下位机也不需要理解地图、规划器和行为树。")
    image(doc, figs["rdk"], "图4  RDK X3 ROS2 桥接与导航数据流")

    heading(doc, "2.2 硬件系统介绍", 2)
    heading(doc, "2.2.1 硬件整体介绍", 3)
    p(doc, "硬件系统包括 RDK X3 上位机、XMC7100 下位控制板、差速底盘、电机驱动、编码器、QMI8658 IMU、USB 激光雷达、相机和电源模块。RDK X3 通过无线网络接入调试终端，并通过串口与 XMC7100 交换控制和反馈数据。XMC7100 通过 TCPWM 输出 PWM 控制左右电机，通过 TCPWM QuadDec 获取左右编码器计数，通过 I2C 访问 QMI8658。雷达在 RDK X3 上表现为 /dev/ydlidar，现场扫描显示该链接指向 /dev/ttyUSB0；底盘串口使用 /dev/ttyS3。")
    placeholder(doc, "硬件整体照片与接线图", "请补充全局照片，并用箭头标出 RDK X3、XMC7100、雷达、相机、左右电机、编码器、电源和 UART 三线连接。")

    heading(doc, "2.2.2 机械设计介绍", 3)
    p(doc, "机械结构采用两轮差速底盘。差速模型以左右轮线速度差产生角速度，软件中轮距参数为 0.165 m。该结构适合室内低速导航和教学实验，因为运动控制可以分解为左右轮速度闭环，而上位机只需输出线速度和角速度。机械实现中需要保证左右轮安装对称、雷达扫描面无遮挡、控制板固定可靠、线束不干涉轮组运动。")
    placeholder(doc, "机械结构局部图", "请补充电机与编码器安装、雷达安装高度、控制板固定方式、底盘俯视图或 CAD/手绘结构图。")

    heading(doc, "2.2.3 电路各模块介绍", 3)
    p(doc, "电路模块分为电源、主控、通信、执行和传感五类。电源模块为 RDK X3、XMC7100、电机驱动和传感器供电；主控模块为 XMC7100；通信模块为 RDK X3 ttyS3 与 XMC7100 Con_UART 的 3.3 V TTL 串口；执行模块为左右电机 PWM 驱动；传感模块包括编码器输入、QMI8658 I2C、USB 激光雷达和相机。固件中的 LED 控制已接入 0x07 功能码，蜂鸣器函数目前保留接口。")
    placeholder(doc, "电路原理图/PCB 截图", "请补充 XMC7100 载板、UART TX/RX/GND、电机驱动 PWM、编码器 A/B 相和 I2C IMU 的 SCH 或 PCB 标注图。")

    heading(doc, "2.3 软件系统介绍", 2)
    heading(doc, "2.3.1 软件整体介绍", 3)
    p(doc, "软件由 XMC7100 固件、RDK X3 桥接脚本和导航配置三组文件构成。XMC7100 固件的主线为 main.c：系统初始化后启动 10 ms SysTick，主循环持续处理 UART 命令、串口事件和周期控制任务。protocol.c 通过状态机接收帧并分发运动、资源控制和 PID 参数；app_motion_control.c 负责编码器测速、目标速度设置、PID 调用和轮速反馈；pid.c 实现增量式 PID 与限幅；imu.c 负责 QMI8658 初始化、数据读取和诊断；Con_uart.c 处理 UART 中断、FIFO 和异常恢复。RDK X3 侧的 originbot_nav 目录则保存 ROS 环境、底盘、雷达、SLAM、导航、地图保存和初始位姿设置脚本。")
    table(doc, ["模块", "文件/目录", "输入", "输出"], [
        ["主循环调度", "main.c", "SysTick、UART 标志", "10 ms 控制、40 ms 反馈"],
        ["协议解析", "protocol.c/h", "UART 字节流", "运动命令、资源控制、PID 更新"],
        ["运动控制", "app_motion_control.c/h", "目标轮速、编码器计数", "PWM 命令、轮速反馈帧"],
        ["PID", "pid.c/h", "设定速度、反馈速度", "左右轮 PWM 调整量"],
        ["IMU", "imu.c/h", "QMI8658 寄存器数据", "加速度、角速度、诊断状态"],
        ["串口与异常", "Con_uart.c/h", "UART FIFO/错误标志", "接收字节、急停恢复"],
        ["RDK 底盘桥", "xmc7100_base_odom_bridge.py", "/cmd_vel、UART 反馈", "运动帧、/odom、/imu、/tf"],
        ["导航脚本", "originbot_nav/*.sh", "地图、参数、雷达", "/scan、/map、Nav2 导航流程"],
    ], widths=[1.2, 1.75, 1.65, 1.75])

    heading(doc, "2.3.2 软件各模块介绍", 3)
    p(doc, "XMC7100 固件流程强调确定性。初始化阶段配置 PWM、编码器、I2C、UART 和 IMU；运行阶段每 10 ms 更新编码器速度并执行 PID；每 40 ms 上报轮速、加速度、角速度、角度占位和状态帧。运动控制采用增量式 PID，默认参数 Kp=0.8、Ki=0.002、Kd=1.0，输出限幅由 MOTOR_MAX_PULSE 限制。编码器速度换算使用轮周长 21.36283 cm 和减速后每圈 2340 计数。")
    p(doc, "RDK X3 底盘桥负责把 ROS2 速度语义翻译成下位机能执行的左右轮速度。对于差速底盘，若线速度为 v、角速度为 w、轮距为 L，则左轮速度为 v - wL/2，右轮速度为 v + wL/2；脚本再将 m/s 转为 mm/s，并按方向字节和低/高字节幅值编码。反馈方向相反：脚本从 0x02 轮速帧恢复左右轮速度，计算线速度、角速度并积分得到 x、y、theta，同时发布 /odom 与 TF；从 0x03 和 0x04 帧恢复 IMU 加速度与角速度，并发布 /imu。")
    image(doc, figs["firmware"], "图5  XMC7100 固件控制流程")
    placeholder(doc, "关键代码截图", "建议补充 main.c 主循环、protocol.c 状态机、app_motion_control.c、pid.c、imu.c、xmc7100_base_odom_bridge.py 的关键代码截图。")

    heading(doc, "2.4 通信协议与数据接口", 2)
    p(doc, "通信协议采用与 OriginBot 风格兼容的轻量帧结构，但本文所有功能描述均以当前工程实现为准。帧头为 0x55，帧尾为 0xBB，校验为载荷字节和的低 8 位。接收端先利用帧头定位，再检查功能码、长度、帧尾和校验，从而降低串口噪声或丢字节造成误动作的概率。")
    image(doc, figs["protocol"], "图6  UART 帧结构与功能码")
    table(doc, ["方向", "功能码", "含义", "当前实现"], [
        ["RDK -> XMC", "0x01", "轮速命令", "left_dir,left_l,left_h,right_dir,right_l,right_h。"],
        ["RDK -> XMC", "0x07", "LED/蜂鸣器/IMU 校准", "LED 已接入，蜂鸣器接口保留，IMU 可重新初始化。"],
        ["RDK -> XMC", "0x08/0x09", "左右 PID 参数", "Kp、Ki、Kd 以参数值×1000 的整数传输。"],
        ["XMC -> RDK", "0x02", "轮速反馈", "用于 RDK X3 计算 /odom。"],
        ["XMC -> RDK", "0x03", "加速度", "低/高字节组成三轴 int16。"],
        ["XMC -> RDK", "0x04", "陀螺仪", "低/高字节组成三轴 int16。"],
        ["XMC -> RDK", "0x05", "角度占位", "当前发送 0，不作为可信姿态来源。"],
        ["XMC -> RDK", "0x06", "状态反馈", "电池默认值、IMU 在线状态、地址、WHO_AM_I、错误码。"],
    ], widths=[1.0, 0.9, 1.55, 2.9])

    heading(doc, "第三部分  完成情况及性能参数", 1)
    heading(doc, "3.1 整体介绍", 2)
    p(doc, "当前工程已经完成了从 XMC7100 固件到 RDK X3 上位机桥接的主体链路。固件层具备 UART 接收、命令解析、编码器速度计算、PID 闭环、PWM 输出、IMU 读取和状态反馈能力；RDK X3 层具备网页遥控、/cmd_vel 转串口、串口反馈转 /odom 和 /imu、雷达启动、SLAM、导航和地图保存脚本。远端扫描确认 RDK X3 当前无线地址为 192.168.0.106，/dev/ttyS3 为底盘串口，/dev/ydlidar 指向 /dev/ttyUSB0，当前没有桥接服务自启动，运行方式更接近实验时手动分终端启动。")
    placeholder(doc, "整机实物正面照片", "请补充整车正面全局照片。")
    placeholder(doc, "整机实物斜 45° 照片", "请补充能同时看到上位机、下位机、雷达、电机和电池布置的照片。")

    heading(doc, "3.2 工程成果", 2)
    heading(doc, "3.2.1 机械成果", 3)
    p(doc, "机械成果为差速移动机器人底盘。本文依据软件参数描述机械模型：左右轮构成差速驱动，轮距按 0.165 m 建模，编码器提供轮速闭环所需反馈。由于尚未提供实物照片和 CAD 图，本节不对材料、尺寸、支架结构作超出证据的扩展描述。")
    placeholder(doc, "机械成果照片", "请补充底盘俯视、侧视、轮组、电机、编码器、雷达固定件照片。")

    heading(doc, "3.2.2 电路成果", 3)
    p(doc, "电路成果体现在 XMC7100 与外设的接口已经被固件调用。PWM 通道用于左右电机方向与占空比控制；QuadDec 计数器用于编码器测速；SCB I2C 用于 QMI8658；SCB UART 用于 RDK X3 通信。串口异常、DMA 异常或 UART 帧错误会触发 Motion_Emergency_Stop 并清理接收缓存，说明固件不仅考虑了正常通信，也考虑了错误恢复路径。")
    placeholder(doc, "电路成果截图", "请补充 XMC7100 载板、RDK X3 串口连接、电机驱动、电源模块、逻辑分析仪或示波器波形。")

    heading(doc, "3.2.3 软件成果", 3)
    p(doc, "软件成果以代码模块和运行脚本为主。XMC7100 工程已经形成清晰的 C 模块边界；RDK X3 端已形成 originbot_nav 运行目录，包含 ros_env.sh、run_base.sh、run_lidar.sh、run_slam.sh、run_nav.sh、save_map.sh、set_initial_pose.sh、hobot_nav2_xmc.yaml、ydlidar_xmc.yaml 和地图文件。手机遥控脚本提供网页按钮和 API，适合底盘调试；底盘里程计桥适合接入 SLAM 和导航。")
    placeholder(doc, "软件界面截图", "请补充手机网页控制界面、ROS2 topic list、RViz 建图、Nav2 目标点导航界面截图。")

    heading(doc, "3.3 特性成果", 2)
    table(doc, ["成果项", "证据来源", "当前状态", "待补充证据"], [
        ["网页遥控", "rdkx3_phone_uart_bridge.py", "已实现前进、后退、左右转、停止和速度滑条", "手机界面截图/视频帧。"],
        ["底盘闭环", "app_motion_control.c、pid.c", "已实现编码器测速、PID 调速和 PWM 输出", "速度阶跃曲线。"],
        ["通信协议", "protocol.c、RDK 桥接脚本", "已实现双向帧和校验", "串口抓包截图。"],
        ["里程计", "xmc7100_base_odom_bridge.py", "已实现轮速积分与 /odom 发布", "ros2 topic echo /odom 截图。"],
        ["IMU", "imu.c、底盘桥脚本", "已实现 QMI8658 读取与 /imu 发布", "IMU 原始值/话题截图。"],
        ["SLAM", "run_slam.sh、地图文件", "已有脚本和地图保存流程", "RViz 地图截图。"],
        ["导航", "run_nav.sh、Nav2 参数", "已有导航启动参数", "目标点导航测试记录。"],
    ], widths=[1.15, 1.8, 2.1, 1.3])

    heading(doc, "3.4 参数与测试结果说明", 2)
    p(doc, "本报告不虚构测试结果。已可从代码确认的参数包括：10 ms 运动控制周期、40 ms 状态反馈周期、115200 bit/s 串口、0.165 m 轮距、2340 编码器计数/轮、21.36283 cm 轮周长、1360 mm/s 固件速度限幅、300 mm/s RDK 底盘桥默认速度限幅、25 Hz 里程计发布频率。现场测试完成后，建议补充直线行驶误差、原地旋转误差、通信丢帧率、急停响应、建图完整性和目标点到达误差。")
    table(doc, ["测试项目", "推荐方法", "记录字段"], [
        ["通信可靠性", "连续发送运动帧并记录解析成功/失败", "帧数、错误帧、恢复次数、急停次数。"],
        ["直线行驶", "设定固定速度行驶 1 m 或 2 m", "距离误差、横向偏差、平均速度。"],
        ["原地旋转", "设定固定角速度旋转 90°/180°/360°", "角度误差、超调、稳定时间。"],
        ["里程计", "对比实测轨迹与 /odom 积分轨迹", "x/y/theta 偏差。"],
        ["SLAM", "绕室内环境完成闭环建图", "地图截图、闭环重合度、TF 连续性。"],
        ["导航", "设置多个目标点", "到达误差、失败原因、避障表现。"],
    ], widths=[1.25, 2.9, 2.2])
    placeholder(doc, "测试照片与曲线", "请补充速度曲线、里程计轨迹、地图截图、导航目标点到达截图或测试表格。")

    heading(doc, "第四部分  总结", 1)
    heading(doc, "4.1 可扩展之处", 2)
    p(doc, "后续扩展应优先围绕证据链补强，而不是盲目增加功能。第一，建立轮径、轮距、编码器符号和 PID 参数的标定流程，使 /odom 与实测轨迹更一致。第二，增加电池电压真实采集、急停按钮和通信心跳计数，把状态帧从诊断辅助提升为安全约束。第三，在 RDK X3 上增加自动启动与日志系统，使 run_base、run_lidar、run_slam、run_nav 的实验流程更稳定。第四，若后续有可靠数据，可引入 EKF 或其他状态估计节点融合轮速与 IMU，但这应建立在当前单源里程计已标定的基础上。")

    heading(doc, "4.2 心得体会", 2)
    p(doc, "本作品的研发过程说明，嵌入式移动机器人并不是简单地把 MCU、电机和上位机拼在一起，而是要为每一层建立清楚的职责边界。XMC7100 适合处理毫秒级外设和闭环控制，RDK X3 适合处理 ROS2 图、传感器驱动、网页服务和导航算法。两者通过 UART 协议连接后，调试路径变得清晰：如果电机不动，先看下位机 PWM 与编码器；如果 /odom 不连续，先看 0x02 轮速反馈；如果导航失败，再看 /scan、/tf、/map 和 Nav2 参数。")
    p(doc, "工程写作同样需要边界意识。本文把“项目已实现内容”“参考资料背景”和“待补充证据”分开表达：已实现内容来自 XMC7100 源码和 RDK X3 目录结构；参考资料只用于说明技术背景；缺少照片或数据的地方以占位框提示补充。这样的写法虽然不如夸大功能显得热闹，但更适合比赛报告和工程复现。")

    heading(doc, "4.3 作者声明与数据可用性", 2)
    p(doc, "本文所述功能以当前工作区 XMC7100 工程和已扫描的 RDK X3 上位机结构为依据。OriginBot 与 XMC7100 载板公开资料仅作为知识背景和接口理解补充。本文未包含学校名称、指导教师等信息。本文使用 AI 辅助进行结构组织、语言整理、流程图生成和参考文献排版，所有技术事实均由项目源码、RDK X3 现场结构和用户提供资料约束。项目数据与代码位于本地工作区；现场照片、代码截图和测试曲线需由作者后续补充。")

    heading(doc, "第五部分  参考文献", 1)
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
