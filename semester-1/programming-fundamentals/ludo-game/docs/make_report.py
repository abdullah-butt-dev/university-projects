"""Builds docs/Ludo_Project_Report.pdf (3 pages). Run: python3 docs/make_report.py  (needs reportlab and pillow)"""
import os
from reportlab.lib.pagesizes import A4
from reportlab.lib import colors
from reportlab.lib.units import cm
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_JUSTIFY, TA_CENTER
from reportlab.platypus import (BaseDocTemplate, PageTemplate, Frame, Paragraph, Spacer, Table, TableStyle,
                                Image, KeepTogether, PageBreak, HRFlowable)
from reportlab.graphics.shapes import Drawing, Rect, String, Line, Polygon
from PIL import Image as PILImage
import math

HERE = os.path.dirname(os.path.abspath(__file__))
SHOTS = os.path.join(HERE, 'screenshots')
OUT = os.path.join(HERE, 'Ludo_Project_Report.pdf')
GITHUB = 'https://github.com/abdullah-butt-dev/ludo-game'
ITCH = 'https://abdullah-butt-dev.itch.io/ludo-game'

BLACK = colors.black
GREY = colors.Color(0.92, 0.92, 0.92)
W, H = A4

body = ParagraphStyle('body', fontName='Times-Roman', fontSize=10, leading=12.6, alignment=TA_JUSTIFY, spaceAfter=3)
bullet = ParagraphStyle('bullet', parent=body, leftIndent=14, bulletIndent=3, spaceAfter=1.5, alignment=TA_JUSTIFY)
h1 = ParagraphStyle('h1', fontName='Times-Bold', fontSize=11.5, leading=14, spaceBefore=7, spaceAfter=1)
sub = ParagraphStyle('sub', fontName='Times-Bold', fontSize=10, leading=12.5, spaceBefore=3, spaceAfter=2)
title = ParagraphStyle('title', fontName='Times-Bold', fontSize=18, leading=22, alignment=TA_CENTER)
tagline = ParagraphStyle('tag', fontName='Times-Italic', fontSize=10.5, leading=13, alignment=TA_CENTER, spaceBefore=2)
cell = ParagraphStyle('cell', fontName='Times-Roman', fontSize=8.8, leading=10.6)
cellb = ParagraphStyle('cellb', parent=cell, fontName='Times-Bold')
cap = ParagraphStyle('cap', fontName='Times-Italic', fontSize=8.6, leading=10.4, alignment=TA_CENTER, spaceBefore=2, spaceAfter=5)
link = ParagraphStyle('link', parent=body, alignment=0)

def P(t, s=body): return Paragraph(t, s)
def B(t): return Paragraph(t, bullet, bulletText='\u2022')

def heading(n, text):
    return [P(f'{n}.&nbsp;&nbsp;{text}', h1), HRFlowable(width='100%', thickness=0.6, color=BLACK, spaceAfter=3)]

def grid(data, widths, header=True, extra=None):
    t = Table(data, colWidths=widths, repeatRows=1 if header else 0)
    st = [('GRID', (0, 0), (-1, -1), 0.6, BLACK), ('VALIGN', (0, 0), (-1, -1), 'MIDDLE'),
          ('TOPPADDING', (0, 0), (-1, -1), 2.5), ('BOTTOMPADDING', (0, 0), (-1, -1), 2.5),
          ('LEFTPADDING', (0, 0), (-1, -1), 4), ('RIGHTPADDING', (0, 0), (-1, -1), 4)]
    if header: st.append(('BACKGROUND', (0, 0), (-1, 0), GREY))
    t.setStyle(TableStyle(st + (extra or [])))
    return t

# ------------------------------------------------------------------ diagram helpers
def box(d, x, y, w, h, lines, fill=colors.white, size=7.3, dashed=False):
    r = Rect(x, y, w, h, strokeColor=BLACK, strokeWidth=0.8, fillColor=fill)
    if dashed: r.strokeDashArray = [3, 2]
    d.add(r)
    lh = size + 1.7
    y0 = y + h / 2 + (len(lines) - 1) * lh / 2 - size * 0.32
    for i, t in enumerate(lines):
        d.add(String(x + w / 2, y0 - i * lh, t, textAnchor='middle', fontSize=size,
                     fontName='Times-Bold' if i == 0 and len(lines) > 1 and not t.startswith(('1.', '2.', '3.', '4.')) and False else 'Times-Roman'))

def title_box(d, x, y, w, h, head, lines, fill=colors.white, size=7.3):
    d.add(Rect(x, y, w, h, strokeColor=BLACK, strokeWidth=0.8, fillColor=fill))
    lh = size + 1.7
    allt = [head] + lines
    y0 = y + h / 2 + (len(allt) - 1) * lh / 2 - size * 0.32
    for i, t in enumerate(allt):
        d.add(String(x + w / 2, y0 - i * lh, t, textAnchor='middle', fontSize=size,
                     fontName='Times-Bold' if i == 0 else 'Times-Roman'))

def diamond(d, cx, cy, w, h, lines, size=7.3):
    d.add(Polygon([cx - w / 2, cy, cx, cy + h / 2, cx + w / 2, cy, cx, cy - h / 2], strokeColor=BLACK, strokeWidth=0.8, fillColor=colors.white))
    lh = size + 1.5
    y0 = cy + (len(lines) - 1) * lh / 2 - size * 0.32
    for i, t in enumerate(lines):
        d.add(String(cx, y0 - i * lh, t, textAnchor='middle', fontSize=size, fontName='Times-Roman'))

def head(d, x, y, ang, s=4.2):
    d.add(Polygon([x, y, x - s * math.cos(ang - 0.4), y - s * math.sin(ang - 0.4), x - s * math.cos(ang + 0.4), y - s * math.sin(ang + 0.4)],
                  fillColor=BLACK, strokeColor=BLACK, strokeWidth=0.3))

def arrow(d, pts, both=False, label=None, lx=0, ly=0):
    for i in range(len(pts) - 1):
        d.add(Line(pts[i][0], pts[i][1], pts[i + 1][0], pts[i + 1][1], strokeColor=BLACK, strokeWidth=0.8))
    (x1, y1), (x2, y2) = pts[-2], pts[-1]
    head(d, x2, y2, math.atan2(y2 - y1, x2 - x1))
    if both:
        (a1, b1), (a2, b2) = pts[1], pts[0]
        head(d, a2, b2, math.atan2(b2 - b1, a2 - a1))
    if label:
        mx, my = (pts[0][0] + pts[-1][0]) / 2 + lx, (pts[0][1] + pts[-1][1]) / 2 + ly
        d.add(String(mx, my, label, fontSize=6.8, fontName='Times-Italic', textAnchor='middle'))

def label(d, x, y, t, size=6.8, anchor='middle', bold=False):
    d.add(String(x, y, t, fontSize=size, fontName='Times-Bold' if bold else 'Times-Italic', textAnchor=anchor))

# ------------------------------------------------------------------ Figure 1: execution flow
def figure1():
    d = Drawing(482, 372)
    label(d, 10, 360, '(a) Program loop', 8.5, 'start', True)
    label(d, 250, 360, '(b) One turn of the game', 8.5, 'start', True)
    d.add(Line(229, 6, 229, 352, strokeColor=BLACK, strokeWidth=0.5, strokeDashArray=[2, 2]))
    X, Wd = 30, 180
    cx = X + Wd / 2
    L = [(318, 28, ['Start: main()']),
         (276, 28, ['platformInit()', 'creates the window, loads the font']),
         (234, 28, ['platformRun(frame)', 'calls frame() again and again']),
         (180, 36, ['1. Read events', 'platformPollEvent: click, Space, Esc', 'handleClick / handleSpace']),
         (128, 36, ['2. update()', 'computer turn, automatic move,', 'skipped turn']),
         (76, 36, ['3. Draw the current screen', 'drawMenu / drawGame /', 'drawGameOver']),
         (30, 28, ['4. gfxPresent()', 'shows the finished frame'])]
    for y, h, t in L: box(d, X, y, Wd, h, t)
    for i in range(len(L) - 1):
        arrow(d, [(cx, L[i][0]), (cx, L[i + 1][0] + L[i + 1][1])])
    arrow(d, [(X, 44), (8, 44), (8, 198), (X, 198)])
    label(d, 19, 118, 'loop', 6.8)
    # right column
    c2 = 315
    box(d, 265, 318, 100, 28, ['rollDice()', 'dice value 1 to 6'])
    diamond(d, c2, 290, 134, 34, ['Any legal move?'])
    diamond(d, c2, 244, 134, 34, ['Only one choice?'])
    box(d, 255, 182, 120, 30, ['Human: click a token', 'CPU: chooseAI()'])
    box(d, 255, 140, 120, 30, ['moveToken()', 'move, capture, reach home'])
    diamond(d, c2, 108, 134, 34, ['All 4 tokens home?'])
    diamond(d, c2, 62, 134, 34, ['Rolled 6 or captured?'])
    box(d, 265, 4, 100, 28, ['endTurn()', 'next player'])
    arrow(d, [(c2, 318), (c2, 307)])
    arrow(d, [(c2, 273), (c2, 261)], label='yes', lx=9)
    arrow(d, [(c2, 227), (c2, 212)], label='no', lx=9)
    arrow(d, [(c2, 182), (c2, 170)])
    arrow(d, [(c2, 140), (c2, 125)])
    arrow(d, [(c2, 91), (c2, 79)], label='no', lx=9)
    arrow(d, [(c2, 45), (c2, 32)], label='no', lx=9)
    # side boxes
    box(d, 410, 276, 66, 28, ['endTurn()', 'next player'])
    arrow(d, [(382, 290), (410, 290)], label='no', ly=3)
    box(d, 410, 230, 66, 28, ['Automatic', 'move'])
    arrow(d, [(382, 244), (410, 244)], label='yes', ly=3)
    arrow(d, [(443, 230), (443, 155), (375, 155)])
    box(d, 410, 94, 66, 28, ['Winner screen', 'state = 2'])
    arrow(d, [(382, 108), (410, 108)], label='yes', ly=3)
    box(d, 410, 48, 66, 28, ['Same player', 'rolls again'])
    arrow(d, [(382, 62), (410, 62)], label='yes', ly=3)
    return d

# ------------------------------------------------------------------ Figure 2: modules and data flow
def figure2():
    d = Drawing(482, 215)
    title_box(d, 0, 150, 148, 56, 'Input', ['mouse / touch / keyboard', 'platformPollEvent()', '(platform back-end)'])
    title_box(d, 167, 150, 148, 56, 'controller.cpp', ['handleClick, handleSpace,', 'update'])
    title_box(d, 334, 150, 148, 56, 'rules.cpp + ai.cpp', ['legalMoves, moveToken, endTurn,', 'rollDice, startGame, chooseAI'])
    arrow(d, [(148, 178), (167, 178)], label='events', ly=3)
    arrow(d, [(315, 178), (334, 178)], label='calls', ly=3)
    box(d, 0, 84, 482, 46, ['state.cpp: game data (global arrays and variables)',
                            'tokens[4][4]    seat[4]    isCpu[4]    captures[4]    diceValue    active    hasRolled    state    message'],
        fill=GREY, size=7.6)
    arrow(d, [(241, 150), (241, 130)], both=True)
    label(d, 247, 138, 'read / write', 6.8, 'start')
    arrow(d, [(408, 150), (408, 130)], both=True)
    label(d, 414, 138, 'read / write', 6.8, 'start')
    title_box(d, 0, 0, 148, 56, 'screens.cpp + board_view.cpp', ['drawMenu, drawGame,', 'drawGameOver, drawBoard'])
    title_box(d, 167, 0, 148, 56, 'draw_helpers.cpp', ['roundRect, button, token,', 'drawDice, text'])
    title_box(d, 334, 0, 148, 56, 'gfx.h + back-end', ['gfxPolygon, gfxCircle, gfxText', 'SFML (desktop) / SDL2 (web)'])
    arrow(d, [(74, 84), (74, 56)])
    label(d, 80, 66, 'read', 6.8, 'start')
    arrow(d, [(148, 28), (167, 28)])
    arrow(d, [(315, 28), (334, 28)])
    d.add(String(408, 62, 'window / browser canvas', fontSize=6.8, fontName='Times-Italic', textAnchor='middle'))
    return d

# ------------------------------------------------------------------ page decoration
def page(c, doc):
    c.saveState()
    c.setStrokeColor(BLACK); c.setLineWidth(0.8)
    c.rect(1.0 * cm, 1.0 * cm, W - 2.0 * cm, H - 2.0 * cm)
    c.setFont('Times-Roman', 9)
    c.drawCentredString(W / 2, 1.45 * cm, f'Page {doc.page} of 3')
    c.restoreState()

doc = BaseDocTemplate(OUT, pagesize=A4, title='Programming Fundamentals Project - Ludo Game',
                      leftMargin=2 * cm, rightMargin=2 * cm, topMargin=1.8 * cm, bottomMargin=2.0 * cm)
doc.addPageTemplates([PageTemplate(id='p', frames=[Frame(2 * cm, 2.0 * cm, W - 4 * cm, H - 3.8 * cm, leftPadding=0, rightPadding=0, topPadding=0, bottomPadding=0)], onPage=page)])
S = []

# ---- title
S += [P('Programming Fundamentals Project \u2013 Ludo Game', title),
      P('A two to four player board game written in C++', tagline), Spacer(1, 4),
      HRFlowable(width='100%', thickness=1.4, color=BLACK, spaceAfter=1), HRFlowable(width='100%', thickness=0.5, color=BLACK, spaceAfter=2)]

# ---- 1 introduction
S += heading(1, 'Introduction')
S += [P('This project is a complete, playable version of the classic board game Ludo for two to four players. Every seat can be played by a person or by the computer. '
        'It is written in C++ and uses the SFML library for graphics on the desktop; the same game code is also compiled to WebAssembly (using SDL2) so that it runs in a web browser. '
        'The project applies the main topics of a first-semester Programming Fundamentals course: variables, arrays, conditions, loops and functions. '
        'It deliberately uses no classes or other object-oriented features. All data is stored in global arrays and all behaviour is written as functions, '
        'grouped into small source files.')]

# ---- 2 requirements
S += heading(2, 'Requirements')
S += [P('Functional requirements', sub),
      B('Support 2, 3 or 4 players, with 0 to 4 of them human and the rest controlled by the computer.'),
      B('Roll a dice, bring a token out of its yard only on a 6, move it along the shared 52-cell track and into its home lane, and finish with an exact roll.'),
      B('Capture an opponent\u2019s token by landing on it, except on safe squares (star squares and start squares); a 6 or a capture gives another turn.'),
      B('Provide a computer player that chooses sensible moves, and make the move automatically when only one choice exists.'),
      B('Show a main menu, a game screen and a winner screen. The first player with all four tokens home wins.'),
      P('Non-functional requirements', sub),
      B('<b>Usability:</b> control with mouse or touch; clear display of the current player; movable tokens glow; the window can be resized.'),
      B('<b>Performance:</b> smooth drawing at about 60 frames per second; the computer answers within about one second.'),
      B('<b>Portability:</b> runs on Windows, Linux and macOS, and in a web browser.'),
      B('<b>Maintainability:</b> modular source files, no object-oriented code, comments in the code and an automated test of the game rules.')]

# ---- 3 technologies
S += heading(3, 'Technologies and Libraries')
S += [P('The program is written in C++17. A small graphics interface (gfx.h) hides the graphics library, so the same game code runs with two different back-ends.', body),
      grid([[P('Tool', cellb), P('Purpose', cellb)],
            [P('C++17', cell), P('Programming language; only functions, arrays and global variables are used.', cell)],
            [P('SFML 2', cell), P('Window, drawing, fonts and mouse/keyboard input for the desktop version.', cell)],
            [P('SDL2', cell), P('Window, drawing and input for the WebAssembly (browser) version.', cell)],
            [P('stb_truetype', cell), P('Public-domain, single-file font renderer used by the SDL2 back-end.', cell)],
            [P('Emscripten', cell), P('Compiler that turns the C++ code into WebAssembly for the browser.', cell)],
            [P('CMake', cell), P('Build system for the desktop version.', cell)],
            [P('Git, GitHub, itch.io', cell), P('Version control, source code hosting, and hosting of the playable web version.', cell)]],
           [3.6 * cm, 13.4 * cm])]

# ---- 4 system design
S += heading(4, 'System Design')
S += [P('Figure 1 shows how the program runs. After start-up, one function, frame(), is repeated about 60 times per second: it reads input, updates the game '
        'and draws the current screen. The right side shows what happens during one turn, from the dice roll to the next player. '
        'Figure 2 shows the modules and how data moves between them: all game data sits in one place (state.cpp); the controller and the rules change it, '
        'and the screens only read it to draw.'),
      Spacer(1, 3), KeepTogether([figure1(), P('Figure 1: Execution flow of the program (a) and of one turn (b)', cap)]),
      KeepTogether([figure2(), P('Figure 2: Modules, major functions, arrays and data flow', cap)]),
      P('<b>Data design.</b> The position of each token is one integer in tokens[player][token]: -1 means in the yard, 0 to 50 on the shared track, 51 to 55 in the home lane and 56 at home. '
        'The 52 track cells are stored in the array TRACK[52][2] as {row, column}; seat[player] gives the player\u2019s board corner and so its start cell.')]
S.append(PageBreak())

# ---- 5 implementation
S += heading(5, 'Implementation')
impl = [[P('File', cellb), P('Main functions and data', cellb), P('Purpose', cellb)],
        [P('main.cpp', cell), P('main, frame', cell), P('Starts the platform layer and repeats frame(): read events, update, draw one screen.', cell)],
        [P('config.cpp / .h', cell), P('TRACK, START, BTN, colors', cell), P('Constants and fixed tables: the 52-cell path, start cells, button positions.', cell)],
        [P('state.cpp / .h', cell), P('tokens, seat, isCpu, active, state', cell), P('Holds all game data as global arrays and variables, plus a simple action timer.', cell)],
        [P('rules.cpp', cell), P('legalMoves, moveToken, endTurn, rollDice, startGame', cell), P('The Ludo rules: valid moves, captures, safe squares, extra turns and winning.', cell)],
        [P('ai.cpp', cell), P('chooseAI, threat', cell), P('Scores every legal move (finish, capture, safety, progress) and picks the best one.', cell)],
        [P('controller.cpp', cell), P('handleClick, handleSpace, update', cell), P('Turns clicks and keys into actions; runs computer turns and automatic moves.', cell)],
        [P('draw_helpers.cpp', cell), P('roundRect, button, token, drawDice', cell), P('Reusable drawing pieces built on the graphics interface.', cell)],
        [P('board_view.cpp', cell), P('drawBoard, computeSpots', cell), P('Draws the board and works out where each token is drawn, spreading stacked tokens.', cell)],
        [P('screens.cpp', cell), P('drawMenu, drawGame, drawGameOver', cell), P('Draws the menu, the game screen with its side panel, and the winner screen.', cell)],
        [P('gfx.h, platform_sfml.cpp, platform_sdl.cpp', cell), P('gfxPolygon, gfxCircle, gfxText, platformPollEvent', cell), P('Graphics and input layer. SFML is used on the desktop, SDL2 for WebAssembly.', cell)],
        [P('tests/sim.cpp', cell), P('main', cell), P('Plays 1,200 full computer games to check the rules and the computer player.', cell)]]
S += [grid(impl, [3.7 * cm, 5.6 * cm, 7.7 * cm])]

# ---- 6 screenshots
S += heading(6, 'Screenshots')
def shot(name, w):
    iw, ih = PILImage.open(os.path.join(SHOTS, name)).size
    return Image(os.path.join(SHOTS, name), width=w, height=w * ih / iw)
sw = 7.0 * cm
notes = [P('<b>Main screen.</b> The player chooses 2 to 4 players and how many of them are human, then presses Start.', cell),
         Spacer(1, 3),
         P('<b>Gameplay screen.</b> Shows the board, the dice, the current player and the tokens of every player (yard, on board, home). Tokens that can move glow.', cell),
         Spacer(1, 3),
         P('<b>Winning screen.</b> Shows the winner, the number of dice rolls and captures, and buttons to play again or return to the menu.', cell)]
shots = Table([[shot('1_main_menu.png', sw), shot('2_gameplay.png', sw)],
               [P('Figure 3: Main screen', cap), P('Figure 4: Gameplay screen', cap)],
               [shot('3_winner_screen.png', sw), notes],
               [P('Figure 5: Winning screen', cap), '']],
              colWidths=[8.5 * cm, 8.5 * cm])
shots.setStyle(TableStyle([('BOX', (0, 0), (-1, -1), 0.6, BLACK), ('LINEAFTER', (0, 0), (0, -1), 0.6, BLACK), ('LINEBELOW', (0, 1), (-1, 1), 0.6, BLACK),
                           ('ALIGN', (0, 0), (-1, -1), 'CENTER'), ('VALIGN', (0, 0), (-1, -1), 'MIDDLE'),
                           ('VALIGN', (1, 2), (1, 2), 'MIDDLE'), ('LEFTPADDING', (1, 2), (1, 2), 8), ('RIGHTPADDING', (1, 2), (1, 2), 8),
                           ('TOPPADDING', (0, 0), (-1, -1), 4), ('BOTTOMPADDING', (0, 0), (-1, -1), 2)]))
S += [shots]

# ---- 7 links
S += heading(7, 'Links')
S += [grid([[P('Source code (GitHub)', cellb), P(f'<link href="{GITHUB}">{GITHUB}</link>', cell)],
            [P('Play online (itch.io)', cellb), P(f'<link href="{ITCH}">{ITCH}</link>', cell)]], [4.2 * cm, 12.8 * cm], header=False)]
doc.build(S)
print('built', OUT)
