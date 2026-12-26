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
REPO = 'https://github.com/abdullah-butt-dev/university-projects'
FOLDER = 'semester-1/programming-fundamentals/ludo-game'
GITHUB = REPO + '/tree/main/' + FOLDER
ITCH = 'https://abdullah-butt-dev.itch.io/ludo-game'

BLACK = colors.black
GREY = colors.Color(0.92, 0.92, 0.92)
W, H = A4

body = ParagraphStyle('body', fontName='Times-Roman', fontSize=11.5, leading=17, alignment=TA_JUSTIFY, spaceAfter=7)
bullet = ParagraphStyle('bullet', parent=body, leftIndent=18, bulletIndent=4, spaceAfter=4)
h1 = ParagraphStyle('h1', fontName='Times-Bold', fontSize=17, leading=21, spaceBefore=16, spaceAfter=3, keepWithNext=1)
sub = ParagraphStyle('sub', fontName='Times-Bold', fontSize=13, leading=17, spaceBefore=10, spaceAfter=4, keepWithNext=1)
title = ParagraphStyle('title', fontName='Times-Bold', fontSize=22, leading=27, alignment=TA_CENTER)
tagline = ParagraphStyle('tag', fontName='Times-Italic', fontSize=13, leading=17, alignment=TA_CENTER, spaceBefore=6)
cell = ParagraphStyle('cell', fontName='Times-Roman', fontSize=10.5, leading=14)
cellb = ParagraphStyle('cellb', parent=cell, fontName='Times-Bold')
cap = ParagraphStyle('cap', fontName='Times-Italic', fontSize=10.5, leading=13, alignment=TA_CENTER, spaceBefore=5, spaceAfter=12)
link = ParagraphStyle('link', parent=body, alignment=0)

def P(t, s=body): return Paragraph(t, s)
def B(t): return Paragraph(t, bullet, bulletText='\u2022')

def heading(n, text):
    return [P(f'{n}.&nbsp;&nbsp;{text}', h1), HRFlowable(width='100%', thickness=0.9, color=BLACK, spaceAfter=8)]

def grid(data, widths, header=True, extra=None):
    t = Table(data, colWidths=widths, repeatRows=1 if header else 0)
    st = [('GRID', (0, 0), (-1, -1), 0.6, BLACK), ('VALIGN', (0, 0), (-1, -1), 'MIDDLE'),
          ('TOPPADDING', (0, 0), (-1, -1), 6), ('BOTTOMPADDING', (0, 0), (-1, -1), 6),
          ('LEFTPADDING', (0, 0), (-1, -1), 7), ('RIGHTPADDING', (0, 0), (-1, -1), 7)]
    if header: st.append(('BACKGROUND', (0, 0), (-1, 0), GREY))
    t.setStyle(TableStyle(st + (extra or [])))
    return t

# ------------------------------------------------------------------ diagram helpers
def box(d, x, y, w, h, lines, fill=colors.white, size=8.4, dashed=False):
    r = Rect(x, y, w, h, strokeColor=BLACK, strokeWidth=0.8, fillColor=fill)
    if dashed: r.strokeDashArray = [3, 2]
    d.add(r)
    lh = size + 1.7
    y0 = y + h / 2 + (len(lines) - 1) * lh / 2 - size * 0.32
    for i, t in enumerate(lines):
        d.add(String(x + w / 2, y0 - i * lh, t, textAnchor='middle', fontSize=size,
                     fontName='Times-Bold' if i == 0 and len(lines) > 1 and not t.startswith(('1.', '2.', '3.', '4.')) and False else 'Times-Roman'))

def title_box(d, x, y, w, h, head, lines, fill=colors.white, size=8.4):
    d.add(Rect(x, y, w, h, strokeColor=BLACK, strokeWidth=0.8, fillColor=fill))
    lh = size + 1.7
    allt = [head] + lines
    y0 = y + h / 2 + (len(allt) - 1) * lh / 2 - size * 0.32
    for i, t in enumerate(allt):
        d.add(String(x + w / 2, y0 - i * lh, t, textAnchor='middle', fontSize=size,
                     fontName='Times-Bold' if i == 0 else 'Times-Roman'))

def diamond(d, cx, cy, w, h, lines, size=8.4):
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
        d.add(String(mx, my, label, fontSize=7.8, fontName='Times-Italic', textAnchor='middle'))

def label(d, x, y, t, size=7.8, anchor='middle', bold=False):
    d.add(String(x, y, t, fontSize=size, fontName='Times-Bold' if bold else 'Times-Italic', textAnchor=anchor))

# ------------------------------------------------------------------ Figure 1: execution flow
def figure1():
    d = Drawing(482, 372)
    label(d, 10, 360, '(a) Program loop', 10, 'start', True)
    label(d, 250, 360, '(b) One turn of the game', 10, 'start', True)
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
    title_box(d, 0, 150, 140, 56, 'Input', ['mouse / touch / keyboard', 'platformPollEvent()', '(platform back-end)'])
    title_box(d, 171, 150, 140, 56, 'controller.cpp', ['handleClick, handleSpace,', 'update'])
    title_box(d, 342, 150, 140, 56, 'rules.cpp + ai.cpp', ['legalMoves, moveToken, endTurn,', 'rollDice, startGame, chooseAI'])
    arrow(d, [(140, 178), (171, 178)], label='events', ly=3)
    arrow(d, [(311, 178), (342, 178)], label='calls', ly=3)
    box(d, 0, 84, 482, 46, ['state.cpp: game data (global arrays and variables)',
                            'tokens[4][4]   seat[4]   isCpu[4]   captures[4]   diceValue   active   hasRolled   state   menuColor   soundOn'],
        fill=GREY, size=8.4)
    arrow(d, [(241, 150), (241, 130)], both=True)
    label(d, 247, 138, 'read / write', 7.8, 'start')
    arrow(d, [(412, 150), (412, 130)], both=True)
    label(d, 418, 138, 'read / write', 7.8, 'start')
    title_box(d, 0, 0, 140, 56, 'screens.cpp + board_view.cpp', ['drawMenu, drawGame,', 'drawGameOver, drawBoard'])
    title_box(d, 171, 0, 140, 56, 'draw_helpers.cpp', ['roundRect, button, token,', 'drawDice, text'])
    title_box(d, 342, 0, 140, 56, 'gfx.h + back-end', ['gfxPolygon, gfxText, platformPlay,', 'platformStore', 'SFML (desktop) / SDL2 (web)'])
    arrow(d, [(70, 84), (70, 56)])
    label(d, 76, 66, 'read', 7.8, 'start')
    arrow(d, [(140, 28), (171, 28)])
    arrow(d, [(311, 28), (342, 28)])
    d.add(String(412, 62, 'window / browser canvas', fontSize=7.8, fontName='Times-Italic', textAnchor='middle'))
    return d

# ------------------------------------------------------------------ page decoration
def page(c, doc):
    c.saveState()
    c.setStrokeColor(BLACK); c.setLineWidth(0.8)
    c.rect(1.0 * cm, 1.0 * cm, W - 2.0 * cm, H - 2.0 * cm)
    c.setFont('Times-Roman', 9)
    c.drawCentredString(W / 2, 1.45 * cm, f'Page {doc.page}')
    c.restoreState()

doc = BaseDocTemplate(OUT, pagesize=A4, title='Programming Fundamentals Project - Ludo Game',
                      leftMargin=2 * cm, rightMargin=2 * cm, topMargin=2.0 * cm, bottomMargin=2.2 * cm)
doc.addPageTemplates([PageTemplate(id='p', frames=[Frame(2 * cm, 2.2 * cm, W - 4 * cm, H - 4.2 * cm, leftPadding=0, rightPadding=0, topPadding=0, bottomPadding=0)], onPage=page)])
S = []

# ---- title
S += [Spacer(1, 2), P('Programming Fundamentals Project \u2013 Ludo Game', title),
      P('A two to four player board game written in C++', tagline), Spacer(1, 10),
      HRFlowable(width='100%', thickness=1.6, color=BLACK, spaceAfter=2), HRFlowable(width='100%', thickness=0.5, color=BLACK, spaceAfter=6)]

# ---- 1 introduction
S += heading(1, 'Introduction')
S += [P('This project is a complete, playable version of the classic board game Ludo for two to four players. Every seat can be played by a person or by the computer.'),
      P('It is written in <b>C++</b>. The desktop version draws its graphics with the <b>SFML</b> library. The same game code is also compiled to <b>WebAssembly</b> (using SDL2), so the game runs in a web browser.'),
      P('Players can pick their color, sound effects can be switched off, a running game is saved automatically so it can be continued later, and the screen adapts to phones held upright or sideways. '
        'The project applies the main topics of a first-semester Programming Fundamentals course: variables, arrays, conditions, loops and functions. '
        'It deliberately uses <b>no classes</b> and no other object-oriented features. All data is stored in global arrays and all behaviour is written as functions, grouped into small source files.')]

# ---- 2 requirements
S += heading(2, 'Requirements')
S += [P('Functional requirements', sub),
      B('Support 2, 3 or 4 players, with 0 to 4 of them human and the rest controlled by the computer.'),
      B('Roll a dice. A token leaves its yard only on a 6, travels the shared 52-cell track, enters its home lane and finishes with an exact roll.'),
      B('Capture an opponent\u2019s token by landing on it, except on safe squares (star squares and start squares). A 6 or a capture gives another turn.'),
      B('Provide a computer player that chooses sensible moves. Make the move automatically when only one choice exists.'),
      B('Show a main menu, a game screen and a winner screen. The first player with all four tokens home wins.'),
      B('Let the first human player choose the color to play. The other players follow clockwise.'),
      B('Play sound effects (dice, move, capture, home, win) and provide a setting to turn sound off.'),
      B('Save the game automatically every turn and offer a Continue button to restore it after the game was closed.'),
      P('Non-functional requirements', sub),
      B('<b>Usability:</b> control with mouse or touch; the current player is always visible; movable tokens glow; the window can be resized.'),
      B('<b>Performance:</b> smooth drawing at about 60 frames per second; the computer answers within about one second.'),
      B('<b>Portability:</b> runs on Windows, Linux and macOS, and in a web browser on phones in portrait or landscape.'),
      B('<b>Maintainability:</b> modular source files, no object-oriented code, comments in the code and an automated test of the game rules.')]

# ---- 3 technologies
S += heading(3, 'Technologies and Libraries')
S += [P('The program is written in C++17. A small graphics interface (gfx.h) hides the graphics library, so the same game code runs with two different back-ends.'),
      Spacer(1, 4),
      grid([[P('Tool', cellb), P('Purpose', cellb)],
            [P('C++17', cell), P('Programming language. Only functions, arrays and global variables are used.', cell)],
            [P('SFML 2', cell), P('Window, drawing, fonts and mouse/keyboard input for the desktop version.', cell)],
            [P('SDL2', cell), P('Window, drawing and input for the WebAssembly (browser) version.', cell)],
            [P('stb_truetype', cell), P('Public-domain, single-file font renderer used by the SDL2 back-end.', cell)],
            [P('Emscripten', cell), P('Compiler that turns the C++ code into WebAssembly for the browser.', cell)],
            [P('Save file / localStorage', cell), P('Stores the saved game and the sound setting (a text file on the desktop, browser storage on the web).', cell)],
            [P('CMake', cell), P('Build system for the desktop version.', cell)],
            [P('Git and GitHub', cell), P('Version control and hosting of the source code and this report.', cell)],
            [P('itch.io', cell), P('Hosting of the playable web version.', cell)]],
           [3.8 * cm, 13.2 * cm])]

# ---- 4 system design
S += heading(4, 'System Design')
S += [P('The program is built around one repeated function, <b>frame()</b>. About 60 times per second it reads input, updates the game and draws the current screen. '
        'Figure 1 shows this loop and the steps of one turn. Figure 2 shows the modules and how data moves between them.'),
      P('Data design', sub),
      P('All game data is kept in global arrays in state.cpp. The position of each token is one integer in <b>tokens[player][token]</b>:'),
      B('<b>-1</b>: the token is in its yard'),
      B('<b>0 to 50</b>: the token is on the shared track'),
      B('<b>51 to 55</b>: the token is in its home lane'),
      B('<b>56</b>: the token is home'),
      P('The 52 track cells are stored in the array <b>TRACK[52][2]</b> as {row, column}. The array <b>seat[player]</b> gives the player\u2019s board corner and therefore its start cell.'),
      Spacer(1, 6),
      KeepTogether([figure1(), P('Figure 1: Execution flow of the program (a) and of one turn (b)', cap)]),
      P('In Figure 2, the controller and the rules change the data; the screens only read it to draw.'),
      Spacer(1, 4), KeepTogether([figure2(), P('Figure 2: Modules, major functions, arrays and data flow', cap)])]
S.append(PageBreak())

# ---- 5 implementation
S += heading(5, 'Implementation')
impl = [[P('File', cellb), P('Main functions and data', cellb), P('Purpose', cellb)],
        [P('main.cpp', cell), P('main, frame', cell), P('Starts the platform layer and repeats frame(): read events, update, draw one screen.', cell)],
        [P('config.cpp / .h', cell), P('TRACK, START, BTN, setLayout', cell), P('Constants and fixed tables: the 52-cell path, start cells, button positions, and the switch between landscape and portrait layout.', cell)],
        [P('state.cpp / .h', cell), P('tokens, seat, isCpu, active, state', cell), P('Holds all game data as global arrays and variables, plus a simple action timer.', cell)],
        [P('rules.cpp', cell), P('legalMoves, moveToken, endTurn, rollDice, startGame, seatFor', cell), P('The Ludo rules: valid moves, captures, safe squares, extra turns and winning.', cell)],
        [P('ai.cpp', cell), P('chooseAI, threat', cell), P('Scores every legal move (finish, capture, safety, progress) and picks the best one.', cell)],
        [P('controller.cpp', cell), P('handleClick, handleSpace, update', cell), P('Turns clicks and keys into actions; runs computer turns and automatic moves.', cell)],
        [P('sound.cpp', cell), P('initSound, playSound, toggleSound', cell), P('Creates the sound effects with simple tone and noise formulas (no sound files) and handles the sound on/off setting.', cell)],
        [P('savegame.cpp, storage.cpp', cell), P('saveGame, loadGame, clearSave, platformStore', cell), P('Saves the running game every turn as one line of numbers and restores it on Continue; stores it in a file or in the browser.', cell)],
        [P('draw_helpers.cpp', cell), P('roundRect, button, token, drawDice', cell), P('Reusable drawing pieces built on the graphics interface.', cell)],
        [P('board_view.cpp', cell), P('drawBoard, computeSpots', cell), P('Draws the board and works out where each token is drawn, spreading stacked tokens.', cell)],
        [P('screens.cpp', cell), P('drawMenu, drawGame, drawGameOver', cell), P('Draws the menu, the game screen with its side panel, and the winner screen.', cell)],
        [P('gfx.h, platform_sfml.cpp, platform_sdl.cpp', cell), P('gfxPolygon, gfxCircle, gfxText, platformPollEvent', cell), P('Graphics and input layer. SFML is used on the desktop, SDL2 for WebAssembly.', cell)],
        [P('web/', cell), P('shell.html, build_web.sh, build_web.bat', cell), P('Page template and scripts that build the WebAssembly version.', cell)],
        [P('tests/sim.cpp', cell), P('main', cell), P('Plays 1,200 full computer games, with every start color, to check the rules and the computer player.', cell)]]
S += [grid(impl, [3.8 * cm, 5.4 * cm, 7.8 * cm])]
S.append(PageBreak())

# ---- 6 screenshots
S += heading(6, 'Screenshots')
def shot(name, w):
    iw, ih = PILImage.open(os.path.join(SHOTS, name)).size
    im = Image(os.path.join(SHOTS, name), width=w, height=w * ih / iw)
    t = Table([[im]], colWidths=[w + 6])
    t.setStyle(TableStyle([('BOX', (0, 0), (-1, -1), 0.9, BLACK), ('ALIGN', (0, 0), (-1, -1), 'CENTER'),
                           ('TOPPADDING', (0, 0), (-1, -1), 3), ('BOTTOMPADDING', (0, 0), (-1, -1), 3),
                           ('LEFTPADDING', (0, 0), (-1, -1), 3), ('RIGHTPADDING', (0, 0), (-1, -1), 3)]))
    return t
S += [P('Main screen', sub), P('The player chooses 2 to 4 players, how many of them are human and the color to play, then presses Start. A saved game shows a Continue button. The Sound button turns sound on or off.'),
      KeepTogether([shot('1_main_menu.png', 12.5 * cm), P('Figure 3: Main screen', cap)]),
      P('Gameplay screen', sub), P('Shows the board, the dice, the current player and the tokens of every player (yard, on board, home). Tokens that can move glow.'),
      KeepTogether([shot('2_gameplay.png', 12.5 * cm), P('Figure 4: Gameplay screen', cap)]),
      P('Portrait layout (phones)', sub), P('When the window or phone is taller than wide, the board moves to the top and the panel below it.'),
      KeepTogether([shot('4_portrait.png', 6.4 * cm), P('Figure 5: Portrait layout', cap)]),
      P('Winning screen', sub), P('Shows the winner, the number of dice rolls and captures, and buttons to play again or return to the menu.'),
      KeepTogether([shot('3_winner_screen.png', 12.5 * cm), P('Figure 6: Winning screen', cap)])]

# ---- 7 links
S += heading(7, 'Links')
S += [Spacer(1, 4), grid([[P('Source code repository (GitHub)', cellb), P(f'<link href="{REPO}">{REPO}</link>', cell)],
            [P('Project folder in the repository', cellb), P(f'<link href="{GITHUB}">{FOLDER}</link>', cell)],
            [P('Play online (itch.io)', cellb), P(f'<link href="{ITCH}">{ITCH}</link>', cell)]], [6.0 * cm, 11.0 * cm], header=False)]
doc.build(S)
print('built', OUT)
