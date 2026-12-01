# Builds wobble-guide.pdf. Run from a folder holding faces/ from tools/shots.py:
#   uvx --with reportlab,pillow python tools/guide.py wobble-guide.pdf
import sys
from reportlab.lib.pagesizes import A4
from reportlab.lib import colors
from reportlab.lib.units import mm
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import Image, PageBreak, SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, KeepTogether

out = sys.argv[1]
INK = colors.HexColor("#1f2430"); ACCENT = colors.HexColor("#e8590c"); SOFT = colors.HexColor("#fff4e6"); LINE = colors.HexColor("#e9d8c4")
ss = getSampleStyleSheet()
H1 = ParagraphStyle("h1", parent=ss["Title"], fontName="Helvetica-Bold", fontSize=28, leading=34, textColor=ACCENT, alignment=0, spaceAfter=4)
SUB = ParagraphStyle("sub", parent=ss["Normal"], fontName="Helvetica", fontSize=11.5, textColor=INK, leading=15, spaceAfter=10)
H2 = ParagraphStyle("h2", parent=ss["Heading2"], fontName="Helvetica-Bold", fontSize=14, textColor=INK, spaceBefore=12, spaceAfter=6)
B = ParagraphStyle("b", parent=ss["Normal"], fontName="Helvetica", fontSize=9.5, textColor=INK, leading=12.5)
BB = ParagraphStyle("bb", parent=B, fontName="Helvetica-Bold")
MONO = ParagraphStyle("m", parent=B, fontName="Courier", fontSize=8, leading=10.5)
NOTE = ParagraphStyle("n", parent=B, textColor=colors.HexColor("#6b5b4b"), fontSize=8.5, leading=11)


def table(rows, widths, head=True):
    data = [[Paragraph(c, BB if (head and i == 0) else B) for c in r] for i, r in enumerate(rows)]
    t = Table(data, colWidths=widths, repeatRows=1 if head else 0)
    st = [("VALIGN", (0, 0), (-1, -1), "TOP"), ("LINEBELOW", (0, 0), (-1, -1), 0.5, LINE),
          ("TOPPADDING", (0, 0), (-1, -1), 4), ("BOTTOMPADDING", (0, 0), (-1, -1), 4)]
    if head:
        st += [("BACKGROUND", (0, 0), (-1, 0), SOFT), ("LINEBELOW", (0, 0), (-1, 0), 1, ACCENT)]
    t.setStyle(TableStyle(st))
    return t


W = A4[0] - 36 * mm
s = []
s += [Paragraph("Wobble", H1),
      Paragraph("A googly-eyed little character on an M5Stack AtomS3R's 128&times;128 screen. Tilt it, tap it, tickle it, shake it.", SUB)]

s += [Paragraph("How to play", H2), table([
    ["Do this", "Wobble does this"],
    ["Tilt it", "Its googly eyes roll towards the ground, overshoot and bounce off the edge"],
    ["Tap the screen", "Says one of 30 daft lines"],
    ["Tap twice", "<b>Sweet Catch</b>: tilt to catch falling sweets, dodge the broccoli. Three lives, speeds up, keeps a high score"],
    ["Tap lots", "Goes red with steam: \"STOP POKING ME!\""],
    ["Hold the screen", "A tickle (giggling, shaking), then heart eyes"],
    ["Jiggle it", "Face wobbles like a jelly, pupils rattle, a wobbly grin and a giggle"],
    ["Shake it", "Wide eyes, puffed cheeks, sweat flying. Harder and it goes dizzy; three dizzy spells and it turns green and feels sick. Stop and it says \"phew\""],
    ["Spin it", "Flat on a table or twirled in a hand: its pupils go round with it, then it staggers"],
    ["Turn it over", "Upside down it panics, face down it complains it's dark, flat on its back it admires the ceiling"],
    ["Knock the table", "Startled: \"woah!\""],
    ["Leave it alone", "Hums when content, hiccups, sneezes, yawns and trumps, asks to play when bored; snores after 45 s, naps after 3 min"],
], [38 * mm, W - 38 * mm])]

s += [Paragraph("Between the big moments", H2),
      Paragraph("It glances about and back at you, breathes and blinks (sometimes twice). Its happiness builds with play and fades when it's ignored or poked, and its smile, pupils and what it says follow. Its eyelids droop before it dozes.", B)]

FACES = [("idle", "Content", "just sitting"), ("talk", "Chatty", "tap it"), ("tickle", "Giggling", "hold the screen"), ("love", "Heart eyes", "let go after a tickle"),
         ("cross", "Cross", "tap it lots"), ("surprised", "Startled", "knock the table"), ("spin", "Spinning", "spin it"), ("stagger", "Woozy", "after a spin"),
         ("dizzy", "Dizzy", "shake it hard"), ("sick", "Sick", "three dizzy spells"), ("phew", "Phew", "stop shaking"), ("upside", "Panicking", "turn it upside down"),
         ("facedown", "In the dark", "lay it face down"), ("flat", "Admiring the ceiling", "lay it on its back"), ("sneeze", "Sneezing", "left alone"), ("fart", "Oops", "left alone"),
         ("yawn", "Yawning", "left alone"), ("hiccup", "Hiccups", "left alone"), ("hum", "Humming", "left alone and happy"), ("asleep", "Snoring", "45 s untouched"),
         ("hungry", "Hungry", "battery below 15 %"), ("plugin", "Plugged in", "on a charger")]
CAP = ParagraphStyle("cap", parent=B, fontName="Helvetica-Bold", fontSize=9, leading=11, alignment=1)
HOW = ParagraphStyle("how", parent=NOTE, fontSize=8, leading=10, alignment=1)
cols, side = 5, 30 * mm
cells = [[Image(f"faces/{f}.png", side, side), Paragraph(t, CAP), Paragraph(h, HOW)] for f, t, h in FACES]
rows = [cells[i:i + cols] + [""] * (cols - len(cells[i:i + cols])) for i in range(0, len(cells), cols)]
grid = Table(rows, colWidths=[W / cols] * cols)
grid.setStyle(TableStyle([("ALIGN", (0, 0), (-1, -1), "CENTER"), ("VALIGN", (0, 0), (-1, -1), "TOP"), ("BOTTOMPADDING", (0, 0), (-1, -1), 8)]))
s += [PageBreak(), Paragraph("Its faces", H2),
      Paragraph("Captured straight off the screen. Each face is animated on the board; this is one frame of it.", NOTE), Spacer(1, 6), grid, PageBreak()]

s += [KeepTogether([Paragraph("How hard is a shake?", H2), table([
    ["Level", "Reaction", "Measured on the real board"],
    ["Below 0.35", "Nothing special, just the jelly wobble", "Still: 0.05"],
    ["0.35 to 1.2", "Jiggled: wobbly grin and giggle", "Handled: 0.2 to 0.9"],
    ["Above 1.2", "Shaken: wide eyes and sweat", "Shaken: 1.5 to 2"],
    ["Above 2.5", "Dizzy", "Shaken hard: 3.1"],
    ["Above 200 &deg;/s", "Spinning: eyes go round", "Not reached yet (73 &deg;/s max)"],
], [32 * mm, 70 * mm, W - 102 * mm]),
    Spacer(1, 4),
    Paragraph("The spin level is still a guess: no recording has reached it. If a proper twirl doesn't send its eyes round, it needs lowering in <font face='Courier'>motion.h</font>.", NOTE)])]

s += [KeepTogether([Paragraph("Battery and sleep", H2), table([
    ["Speed and screen", "Runs at 80 MHz, backlight at about a third"],
    ["Nap", "After 3 minutes untouched the screen goes off and it light-sleeps until the screen is pressed. It gives up fretting about being upside down after 10 s, so it still naps"],
    ["Gauge", "With the Atomic Battery Base, a gauge in the corner shows the charge, estimated from the cell voltage"],
    ["Charging", "Shown on a computer's USB straight away; on a wall charger after about a minute of rising voltage"],
    ["Low", "Below 15 % it asks to be fed electricity; below 5 % it naps after 20 s"],
    ["On a computer", "It doesn't nap"],
], [32 * mm, W - 32 * mm], head=False)])]

s += [KeepTogether([Paragraph("Build and flash", H2),
    Paragraph("cd wobble<br/>arduino-cli compile --fqbn \"esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PSRAM=disabled\" .<br/>"
              "arduino-cli upload &nbsp;--fqbn \"esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PSRAM=disabled\" -p /dev/cu.usbmodem1101 .", MONO),
    Spacer(1, 4),
    Paragraph("Libraries: M5Unified, M5GFX. Add <font face='Courier'>-DWOBBLE_NAP_MS=20000</font> for a test build that naps after 20 s. Add your own lines in <font face='Courier'>lines.h</font>.", B)])]


def footer(c, d):
    c.saveState(); c.setFont("Helvetica", 7.5); c.setFillColor(colors.HexColor("#9a8a7a"))
    c.drawString(18 * mm, 10 * mm, "Wobble v1.0.0 · November 2026"); c.drawRightString(A4[0] - 18 * mm, 10 * mm, f"{d.page}"); c.restoreState()


SimpleDocTemplate(out, pagesize=A4, leftMargin=18 * mm, rightMargin=18 * mm, topMargin=16 * mm, bottomMargin=16 * mm,
                  title="Wobble", author="").build(s, onFirstPage=footer, onLaterPages=footer)
