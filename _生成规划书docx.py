# -*- coding: utf-8 -*-
"""生成《大学生职业生涯规划书》（简版·扩写，约 700 字）"""
from docx import Document
from docx.shared import Pt, Cm
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn

SONG, HEI = "宋体", "黑体"
doc = Document()

for s in doc.sections:
    s.top_margin = Cm(2.8)
    s.bottom_margin = Cm(2.8)
    s.left_margin = Cm(3.0)
    s.right_margin = Cm(3.0)

st = doc.styles["Normal"]
st.font.name = SONG
st.font.size = Pt(12)
st.element.rPr.rFonts.set(qn("w:eastAsia"), SONG)
st.paragraph_format.line_spacing = 1.5
st.paragraph_format.space_after = Pt(0)


def fmt(run, font=SONG, size=12, bold=False):
    run.font.name = font
    run.font.size = Pt(size)
    run.bold = bold
    run._element.get_or_add_rPr().rFonts.set(qn("w:eastAsia"), font)
    return run


def para(text="", size=12, font=SONG, bold=False, indent=True,
         before=0, after=0, align=None):
    p = doc.add_paragraph()
    pf = p.paragraph_format
    pf.space_before = Pt(before)
    pf.space_after = Pt(after)
    if indent:
        pf.first_line_indent = Pt(size * 2)
    if align is not None:
        p.alignment = align
    if text:
        fmt(p.add_run(text), font, size, bold)
    return p


para("大学生职业生涯规划书", size=20, font=HEI, bold=True,
     indent=False, align=WD_ALIGN_PARAGRAPH.CENTER, after=6)
para("张职成　物联网工程（26 物联本1）　2026402183", size=10.5,
     indent=False, align=WD_ALIGN_PARAGRAPH.CENTER, after=18)

para("物联网工程这个专业听起来很宽，落到具体岗位上其实很集中：一头在设备端，把硬件和固件做出来；"
     "另一头在系统端，把设备和平台连起来。两头都值得做，但总得先选一条走通。")

para("一、目标", size=12, font=HEI, bold=True, indent=False, before=10, after=2)
para("物联网这个专业，落到工作上大多是设备端和系统端的具体岗位。打算走嵌入式软件这条路："
     "先把单片机和 C 语言的基础打牢，再往嵌入式 Linux 的应用与驱动方向走，"
     "目标岗位是嵌入式软件工程师。本科四年只是起点，毕业之后打算继续读研——"
     "嵌入式越往深里走，驱动、内核、实时系统这些内容越需要系统的训练，"
     "而研发岗位对学历的要求也在往上走，本科直接就业大多停在应用层。"
     "选这条路的理由很实在：这一行靠作品说话，代码能不能在板子上跑起来、"
     "出了问题能不能自己定位到原因，一眼就看得出来，学校教的理论够用，"
     "剩下的功夫全在动手上，这比背概念更对胃口；相比之下，"
     "纯管理、纯销售的岗位暂时提不起兴趣，也不愿意把四年过成一场考试。")

para("二、规划", size=12, font=HEI, bold=True, indent=False, before=10, after=2)
para("大一以打基础为主：把 C 语言学扎实，参加一次程序设计类竞赛练手，"
     "同时稳住高数、物理、英语这些课程，期末不挂科，英语过四级。"
     "比赛的名次不必看得太重，主要想知道自己在同龄人里排在哪一档，差多少。"
     "大二开始接触硬件，学习单片机的常用外设，再学实时操作系统和嵌入式 Linux 的基本用法，"
     "争取做出一个能完整演示、也能讲清楚设计思路的项目，而不是只会点灯。"
     "这一年课程最挤，模电、数电、操作系统、计算机网络挤在一起，"
     "所以技术上的重活放在假期和周末，学期中保证课程不掉队。"
     "大三把项目和基础课收尾，寒假起转入备考，暑假留校复习，不再安排长期实习；"
     "若时间允许，争取一段一个月以内的短期实习或校内项目，复试时也拿得出手。"
     "大四上学期全力准备初试，十二月下旬进考场，次年春天准备复试，"
     "同时把毕业设计做完，题目尽量和报考方向贴近。四年下来，"
     "目标是既有一份能讲的技术积累，也有一张继续读书的录取通知。")

para("三、准备", size=12, font=HEI, bold=True, indent=False, before=10, after=2)
para("四年里变数不少：可能某门课挂了，可能比赛没拿到名次，也可能学到一半发现自己更喜欢别的方向。"
     "计划得留余地——每学期末回头看一眼，进度落后就往后顺延，方向要改就早改，别拖到毕业前才慌。"
     "考研同样有考不上的可能，所以功课不能只押一边：技术底子留着，简历也随时能拿出手，"
     "真到了那一步，还有春招和再考一年的选择。眼下能做的还是那件小事："
     "每天写一点代码，把不会的地方当场弄懂，别让问题攒着——"
     "攒到最后，问题不会自己消失，只会变成复试时答不上来的一句话。")

doc.save(r"C:\Users\hp\Desktop\张职成 大学生职业生涯规划书（考研版）.docx")
print("saved")
