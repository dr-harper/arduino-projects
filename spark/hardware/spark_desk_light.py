"""
Spark desk light, neon style: the outline of a lightning bolt drawn as one
closed neon tube, its bottom point standing in a black shoe on a round
plinth. Lit from inside by a 5mm WS2812B strip round the inside of the
outer wall, so both the front and the back glow, driven by an ESP32-C3
Super Mini on the lead itself. Built in FreeCAD.

The tube is 14mm square with rounded corners, like flat-backed LED neon
flex: on each face a white diffuser band framed by a thin yellow rim, with
yellow walls round the outside and round the hollow middle.

Parts:

The tube pieces are each turned about 35 degrees to lie across the bed,
which they fill: three plates in all (see spark_desk_light_P2S.3mf).

- Tube shell (yellow) + diffuser (white): one two-colour print, front face
  down, so the diffuser is the first FRONT mm of the print and comes out
  bed-smooth. The shell's back is open, with a ridge round its rims. Its
  outer and inner walls only meet through the diffuser, fused to both.
- Back frame (yellow) + back diffuser (white): one two-colour print, the
  flat back, outside face down, so it is bed-smooth too. The frame's
  groove takes the shell's ridge. At the bottom point, a slim housing rises
  from the back diffuser into the channel, between the strip's two ends,
  with the slot the post's tongue clips into.
- Strip: stuck to the inside of the outer wall, LEDs facing across the
  channel, all the way round the bolt from one side of the bottom point to
  the other; it bends round the corners in its own plane, so no cuts. The
  wires leave from its start, at the bottom point.
- Shoe (black): one print with its plinth, upright as it sits, no
  supports, about an hour. A U-shaped boot round the point's outside: its
  walls hug the tube's outer edges up both sides, and thin lips over the
  front and back cover only the outer SHOE_LIP of the yellow rim, so the
  white diffuser shows in full. The bolt drops in from above, along its
  own bisector, and wedges in the V; a dab of glue on the lips holds it if
  wanted. The point's slot and the clip's housing behind it are left
  unused. The plinth is solid, low and tapering, centred under the light's
  centre of mass rather than under the shoe, so the shoe sits off to one
  side of it.
- The lead: the strip's three wires leave through the hole in the point's
  underside, in front of the slot, into a groove under the point that runs
  out through the shoe's back and across the plinth to its back edge. Lay
  the lead in, board already on it, then drop the bolt in on top.

Wiring (mains only, no battery: USB-C into the board's own socket):

    C3 5V  ── 1N4001 ──────────► strip +  (about 4.3V)
    C3 GND ────────────────────► strip -
    C3 GPIO4 ── 330R ──────────► strip DIN
    470uF 10V across strip + and - at the board end

- The diode drops the strip's supply below 5V so the C3's 3.3V data is a
  clean high (WS2812B wants 0.7 x VDD); at a full 5V it is marginal.
- GPIO4 avoids the C3's strapping pins (2, 8, 9); 8 is the onboard LED.
- Strip: 5mm WS2812B at 60 LEDs/m, about 70cm round the outer wall, so
  42 LEDs (count them once it is stuck in). The firmware caps the strip at
  about 0.4A so any USB plug copes.

Stability: the bolt is light and tall; the build prints the angle the
light tips at. Coins or washers stuck under the plinth, or more infill,
bring it up.

Coordinates as assembled: the bolt drawn in the xz plane, z up, z 0 the top
of the base, the front of the tube at y 0 and its back towards +y.

Writes spark_desk_light.FCStd beside this file, and a STEP as assembled, and an STL
per part laid out to print. The build stops if any two parts overlap, if
the bolt would catch lifting straight out of its shoe, if a lip reaches
the white, or if the lead's groove is blocked.

Run headless:
    /Applications/FreeCAD.app/Contents/Resources/bin/freecadcmd \\
        spark_desk_light.py
"""

import math
import os
import sys

import FreeCAD
import MeshPart
import Part

EXPORT_DIR = os.path.dirname(os.path.abspath(__file__))
V = FreeCAD.Vector


def box(x, y, z) -> "Part.Shape":
    return Part.makeBox(x[1] - x[0], y[1] - y[0], z[1] - z[0], V(x[0], y[0], z[0]))


def export_stl(shape: "Part.Shape", path: str) -> None:
    MeshPart.meshFromShape(Shape=shape, LinearDeflection=0.01, AngularDeflection=0.1).write(path)

# --- tube -----------------------------------------------------------------
# The tube's centre line: a closed loop round the outline of a lightning
# bolt, (x, z, bend radius) clockwise from the top left. At 11 the tube's
# edges bend round 18 on the outside of a corner and 4 on the inside; the
# three points bend tighter, so they stay sharp.
BOLT = [(-4, 196, 11), (40, 196, 11), (16, 122, 11), (46, 122, 8), (-26, -40, 7.5), (-4, 84, 11), (-34, 84, 8)]
# the outline grown so each tube piece, turned to lie across the P2S's bed
# (see bed_turn), just fits it; only the corners move, so the bends, the
# tube's section, the strip's channel and the clip stay as drawn
SCALE = 1.48
BED, BED_MARGIN = 256.0, 4.0
TIP = 4                 # the bottom point, in the shoe
CRADLE = 8.0            # the shoe's floor under the point, along its bisector: room for the lead to bend back gently
WIDTH = 14.0            # across the tube, seen from the front
SHELL = 11.0            # front face to the shell's open back
FRONT = 1.2             # the diffuser: six 0.2mm layers of white
WALL = 1.6              # outer and inner walls: four 0.4mm perimeters
RIM = 2.4               # yellow frame round the diffuser, from the outside
RIDGE = (0.8, 1.5)      # width (the wall's inner half) and height of the shell's ridge
GROOVE_CLEARANCE = 0.15
BACK = 3.0              # the flat back: groove depth plus a solid rim

# --- the point (as printed) -----------------------------------------------
# Built in a frame along the point's bisector: u across it, v (= y - POST_Y)
# towards the back, t down it from the point's centre line (see leg_frame).
# The printed bolt has a slot up its point into a housing on the back, for
# a clip this design no longer uses, and a wire hole in front of it.
POST_Y = (SHELL + BACK) / 2   # the bisector's plane, the middle of the tube front to back
CLEARANCE = 0.2
TONGUE_HALF = 1.8       # u: the slot's half width, less CLEARANCE
TONGUE_V = (1.0, 5.0)   # v: its front and back, less CLEARANCE
TONGUE_TIP = -4.2       # t: its top, up to the tip's inner wall, less the housing's roof
HOUSING_WALL = 1.0
POCKET_T = (-3.7, -1.0) # the housing's side windows
BORE_R, BORE_V = 1.3, -2.5   # the wire hole (BORE_R + 0.1), in front of the slot

# --- shoe -----------------------------------------------------------------
SHOE_UP = 30.0          # how far the shoe's walls rise above the point's underside, along the bisector
SHOE_WALL = 2.4         # round the tube's outer edge
SHOE_LIP = 1.8          # how far the lips reach in over the front and back, inside the 2.4 rim
LIP_T = 1.6             # the lips' thickness
SHOE_FIT = 0.15         # all round the tube
PLINTH_R = (50.0, 47.0) # bottom and top radius: a low taper
PLINTH_H = 8.0          # solid; the infill sets its weight
PLINTH_SHIFT = 30.0     # its centre, from under the point, towards the bolt's lean: under the light's centre of mass
LEAD_GROOVE = (6.0, 4.0)     # width, and depth into the plinth's top, of the lead's groove: with CRADLE, ~12mm of fall for its bend
SHOE_G = 23.4           # its printed weight, from the slicer, for the tip angle


# --- tube -----------------------------------------------------------------

def band(half_width: float, y: float = 0.0) -> "Part.Face":
    """The tube seen from the front, half_width either side of its centre
    line: a ring round the bolt, each corner bent like a neon tube, every
    edge round the same centre as the centre line, so the tube keeps its
    width through the bends."""
    face = outline(half_width, y).cut(outline(-half_width, y))
    if len(face.Faces) != 1 or not face.isValid():
        raise RuntimeError(f"band({half_width}) is not one valid face")
    return face.Faces[0]


def outline(offset: float, y: float = 0.0) -> "Part.Face":
    """The centre line's loop grown by offset (shrunk if negative), filled."""
    return Part.Face(centre_line(y).makeOffset2D(offset, 0, False, False))


def corner(i: int, y: float = 0.0) -> tuple:
    """Corner i's two tangent points, its arc's middle and centre, and its
    bisector (pointing in, towards the arc's centre)."""
    pts = [V(x, y, z) for x, z, _ in bolt()]
    r = BOLT[i][2]
    vertex = pts[i]
    u1, u2 = pts[i - 1] - vertex, pts[(i + 1) % len(pts)] - vertex
    u1.normalize()
    u2.normalize()
    half = math.acos(max(-1.0, min(1.0, u1.dot(u2)))) / 2   # half the angle between the sides
    reach = r / math.tan(half)                               # from the corner to where the arc starts
    bisector = u1 + u2
    bisector.normalize()
    centre = vertex + bisector * (r / math.sin(half))
    return vertex + u1 * reach, centre - bisector * r, vertex + u2 * reach, centre, bisector


def centre_line(y: float) -> "Part.Wire":
    """The bolt's loop with each corner rounded to its bend radius."""
    corners = [corner(i, y) for i in range(len(BOLT))]
    edges = []
    for i, (a, mid, b, _, _) in enumerate(corners):
        nxt = corners[(i + 1) % len(corners)][0]
        if (nxt - b).dot(V(*bolt_side(i))) < 1:
            raise RuntimeError(f"the bends at corners {i} and {i + 1} overlap")
        edges += [Part.Arc(a, mid, b).toShape(), Part.LineSegment(b, nxt).toShape()]
    return Part.Wire(edges)


def bolt_side(i: int) -> tuple:
    """The direction from corner i to the next, as (x, 0, z)."""
    pts = bolt()
    (x0, z0, _), (x1, z1, _) = pts[i], pts[(i + 1) % len(pts)]
    n = math.hypot(x1 - x0, z1 - z0)
    return (x1 - x0) / n, 0, (z1 - z0) / n


def bolt() -> list:
    """BOLT, raised so the tip clears the base by CRADLE along the post."""
    drawn = [(x * SCALE, z * SCALE, r) for x, z, r in BOLT]
    x, z, r = drawn[TIP]
    # the tip's bisector, in the drawing's own coordinates
    n = len(drawn)
    (xa, za, _), (xb, zb, _) = drawn[TIP - 1], drawn[(TIP + 1) % n]
    u1, u2 = V(xa - x, 0, za - z), V(xb - x, 0, zb - z)
    u1.normalize()
    u2.normalize()
    half = math.acos(u1.dot(u2)) / 2
    b = u1 + u2
    b.normalize()
    apex = V(x, 0, z) + b * (r / math.sin(half) - r)   # the centre line's lowest point
    rise = (CRADLE + WIDTH / 2) * b.z - apex.z   # d = -b points down the post
    return [(px, pz + rise, pr) for px, pz, pr in drawn]


def prism(face: "Part.Face", y0: float, y1: float) -> "Part.Shape":
    f = face.copy()
    f.translate(V(0, y0 - f.BoundBox.YMin, 0))
    return f.extrude(V(0, y1 - y0, 0))


def end_axis() -> tuple:
    """The tip: its centre line's lowest point, and the way out of it, down
    the bisector, which the post carries on along."""
    _, mid, _, _, bisector = corner(TIP)
    return mid, -bisector


def tube_shell() -> tuple:
    """(shell, diffuser): the yellow shell and the white band in its front."""
    outer = band(WIDTH / 2)
    shell = prism(outer, 0, SHELL).cut(prism(band(WIDTH / 2 - WALL), FRONT, SHELL + 1))
    ridge = prism(band(WIDTH / 2 - WALL + RIDGE[0]), SHELL, SHELL + RIDGE[1]).cut(
        prism(band(WIDTH / 2 - WALL), SHELL - 1, SHELL + RIDGE[1] + 1))
    shell = shell.fuse(ridge).cut(on_leg(wire_hole().fuse(slot())))
    diffuser = prism(band(WIDTH / 2 - RIM), 0, FRONT)
    # the loop's outer and inner walls meet only through the diffuser, which
    # prints fused to both, so the yellow is two pieces until it does
    return one_solid(shell.cut(diffuser), "tube shell", 2), one_solid(diffuser, "diffuser")


def slot() -> "Part.Shape":
    """Local: the tongue's way in, through the tip and up the housing."""
    w = TONGUE_HALF + CLEARANCE
    return box((-w, w), (TONGUE_V[0] - CLEARANCE, TONGUE_V[1] + CLEARANCE), (TONGUE_TIP - CLEARANCE, 30))


def back() -> tuple:
    """(frame, diffuser): the flat back's yellow frame, grooved for the
    shell's ridge, with the clip's housing standing on the white window.
    The housing is yellow so the print only swaps colour for the window's
    layers: white, it would swap twice a layer up to the frame's full height,
    over twice the time and most of the filament lost to purging."""
    top = SHELL + BACK
    frame = prism(band(WIDTH / 2), SHELL, top).cut(prism(band(WIDTH / 2 - RIM), SHELL - 1, top + 1))
    c = GROOVE_CLEARANCE
    groove = prism(band(WIDTH / 2 - WALL + RIDGE[0] + c), SHELL - 1, SHELL + RIDGE[1] + c).cut(
        prism(band(WIDTH / 2 - WALL - c), SHELL - 2, SHELL + RIDGE[1] + 2))

    w = TONGUE_HALF + CLEARANCE + HOUSING_WALL
    v0 = TONGUE_V[0] - CLEARANCE - HOUSING_WALL
    housing = on_leg(box((-w, w), (v0, top - FRONT - POST_Y), (TONGUE_TIP - CLEARANCE - HOUSING_WALL, WIDTH)))
    housing = housing.common(prism(band(WIDTH / 2 - WALL - 0.05), FRONT, top))
    v = (TONGUE_V[0] - CLEARANCE, TONGUE_V[1] + CLEARANCE)     # the slot's depth only, not out through the back
    windows = [box((TONGUE_HALF, w + 1), v, POCKET_T), box((-w - 1, -TONGUE_HALF), v, POCKET_T)]
    frame = frame.cut(groove).fuse(housing).cut(on_leg(slot().fuse(windows)))
    diffuser = prism(band(WIDTH / 2 - RIM), top - FRONT, top)
    return one_solid(frame, "back frame"), one_solid(diffuser, "back diffuser")


# --- post and clip --------------------------------------------------------

def leg_frame() -> "FreeCAD.Matrix":
    """Local (u, v, t) to assembled (x, y, z): t runs down the post's axis
    from the tip's centre line, so the tip's outside is at t WIDTH / 2; v is
    y, the post's axis is at v 0, y POST_Y."""
    e, d = end_axis()
    u = V(d.z, 0, -d.x)     # u x v = d, so the frame is right-handed
    return FreeCAD.Matrix(u.x, 0, d.x, e.x,
                          u.y, 1, d.y, POST_Y,
                          u.z, 0, d.z, e.z,
                          0, 0, 0, 1)


def on_leg(shape: "Part.Shape") -> "Part.Shape":
    s = shape.copy()
    s.transformShape(leg_frame())
    return s


def base_t() -> float:
    """t where the post's axis meets the base's top."""
    e, d = end_axis()
    return -e.z / d.z


def wire_hole() -> "Part.Shape":
    """Local: through the underside of the tip, in line with the post's
    bore only when the tube is home in the cup."""
    return Part.makeCylinder(BORE_R + 0.1, 6, V(0, BORE_V, 3))


# --- shoe -----------------------------------------------------------------

def foot() -> "FreeCAD.Vector":
    """Where the bisector meets the plinth's top."""
    e, d = end_axis()
    return e + d * base_t()


def plinth_centre() -> "FreeCAD.Vector":
    """PLINTH_SHIFT on from under the point, under the bolt's lean."""
    _, d = end_axis()
    f = foot()
    return V(f.x + math.copysign(PLINTH_SHIFT, -d.x), POST_Y, 0)


def lead_x() -> float:
    """x where the wire hole leaves the point's underside."""
    return on_leg_pt(0, WIDTH / 2).x


def on_leg_pt(u: float, t: float) -> "FreeCAD.Vector":
    return leg_frame().multiply(V(u, 0, t))


def lead_groove() -> "Part.Shape":
    """Under the point, from in front of the wire hole out through the
    shoe's back and across the plinth to its back edge, open from above all
    the way: the lead is soldered at both ends, so it lays in, never threads."""
    c, (w, depth) = plinth_centre(), LEAD_GROOVE
    x = lead_x()
    return box((x - w / 2, x + w / 2), (POST_Y + BORE_V - w / 2, c.y + PLINTH_R[0] + 1), (-depth, 500))


def shoe() -> "Part.Solid":
    """The shoe and its plinth, one print."""
    e, d = end_axis()
    top_t = WIDTH / 2 - SHOE_UP
    reach = BOLT[TIP][2] + WIDTH / 2 + SHOE_FIT + SHOE_WALL     # its outside, round the point's curve
    below = on_leg(box((-reach, reach), (-50, 50), (-BOLT[TIP][2], base_t() + PLINTH_H / -d.z + 5)))
    above = on_leg(box((-200, 200), (-50, 50), (top_t, 500)))
    y0, y1 = -SHOE_FIT - LIP_T, SHELL + BACK + SHOE_FIT + LIP_T
    # round the tube's outer edge up from the point, and solid below the
    # point's curve down into the plinth
    body = prism(outline(WIDTH / 2 + SHOE_FIT + SHOE_WALL), y0, y1).fuse(
        below.common(box((-500, 500), (y0, y1), (-500, 500))))
    body = body.common(above)
    # the tube's room, and the lips: front and back, only over the rim's outer SHOE_LIP
    body = body.cut(prism(outline(WIDTH / 2 + SHOE_FIT), -SHOE_FIT, SHELL + BACK + SHOE_FIT))
    body = body.cut(prism(outline(WIDTH / 2 - SHOE_LIP), y0 - 1, y1 + 1))
    c = plinth_centre()
    plinth = Part.makeCone(PLINTH_R[0], PLINTH_R[1], PLINTH_H, V(c.x, c.y, -PLINTH_H))
    body = body.common(box((-500, 500), (-500, 500), (-PLINTH_H, 500))).fuse(plinth)
    return one_solid(body.cut(lead_groove()), "shoe")


def check_assembly(bolt_parts: "Part.Shape", shoe_part: "Part.Shape") -> None:
    """Raise unless the bolt lifts straight out along its bisector, the lips
    stay off the white, and the lead's groove is clear from the hole out."""
    _, d = end_axis()
    for k in range(1, int(SHOE_UP) + 2):
        lifted = bolt_parts.copy()
        lifted.translate(d * -k)
        hit = lifted.common(shoe_part).Volume
        if hit > 0.01:
            raise RuntimeError(f"the bolt catches in its shoe {k}mm up: {hit:.2f} mm³")
    white = prism(band(WIDTH / 2 - RIM), -10, SHELL + BACK + 10)
    hit = white.common(shoe_part).Volume
    if hit > 0.01:
        raise RuntimeError(f"the shoe covers the white diffuser: {hit:.2f} mm³")
    # the lead's whole way, from under the hole out past the plinth's edge,
    # is open straight up: nothing of the shoe over it anywhere
    c = plinth_centre()
    x = lead_x()
    lead = box((x - 1.4, x + 1.4), (POST_Y + BORE_V - 1.4, c.y + PLINTH_R[0] + 5), (-LEAD_GROOVE[1] + 0.1, 500))
    hit = lead.common(shoe_part).Volume
    if hit > 0.01:
        raise RuntimeError(f"the lead's way is closed over: {hit:.2f} mm³, so a soldered lead can't lay in")


def tip_angle(bolt_parts: list, shoe_part: "Part.Shape", bolt_g: float, shoe_g: float) -> float:
    """Degrees the light tilts, the worst way, before it falls: its centre
    of mass over the plinth's edge, from the parts' printed weights."""
    vol = sum(p.Volume for p in bolt_parts)
    com = sum((p.CenterOfMass * (bolt_g * p.Volume / vol) for p in bolt_parts), V()) + shoe_part.CenterOfMass * shoe_g
    com = com * (1 / (bolt_g + shoe_g))
    c = plinth_centre()
    off = math.hypot(com.x - c.x, com.y - c.y)
    return math.degrees(math.atan2(PLINTH_R[0] - off, com.z + PLINTH_H))


# --- build ----------------------------------------------------------------

def one_solid(shape: "Part.Shape", name: str, solids: int = 1) -> "Part.Shape":
    """The shape as `solids` valid solids (one unless asked), faces merged."""
    merged = shape.removeSplitter()
    shape = merged if merged.isValid() else shape   # merging the cover's faces can break it
    if len(shape.Solids) != solids or not shape.isValid():
        raise RuntimeError(f"{name}: {len(shape.Solids)} solids, valid {shape.isValid()}")
    return shape.Solids[0] if solids == 1 else Part.makeCompound(shape.Solids)


def posed(shape: "Part.Shape", axis: "FreeCAD.Vector", angle: float, ref: "Part.Shape") -> "Part.Shape":
    """Turned to print, moved so `ref` (turned the same way) stands on z 0;
    a part and its inlay share one ref so they stay registered."""
    s, r = shape.copy(), ref.copy()
    for x in (s, r):
        x.rotate(V(0, 0, 0), axis, angle)
    s.translate(V(0, 0, -r.BoundBox.ZMin))
    return s


def bed_turn(pose: float) -> float:
    """The turn about z, in half degrees, that fits the tube (turned `pose`
    about x to print) in the smallest square; raises if that is past the bed."""
    face = outline(WIDTH / 2)
    face.rotate(V(0, 0, 0), V(1, 0, 0), pose)

    def side(turn: float) -> float:
        f = face.copy()
        f.rotate(V(0, 0, 0), V(0, 0, 1), turn)
        return max(f.BoundBox.XLength, f.BoundBox.YLength)

    turn = min((d / 2 for d in range(360)), key=side)
    if side(turn) > BED - 2 * BED_MARGIN:
        raise RuntimeError(f"the tube needs {side(turn):.1f}mm square on the bed, past {BED - 2 * BED_MARGIN:.0f}")
    return turn


def build():
    os.makedirs(EXPORT_DIR, exist_ok=True)
    shell, diffuser = tube_shell()
    frame, back_diffuser = back()
    parts = [("TubeShell", shell), ("Diffuser", diffuser), ("BackFrame", frame), ("BackDiffuser", back_diffuser),
             ("Shoe", shoe())]

    for i, (a, sa) in enumerate(parts):
        for b, sb in parts[i + 1:]:
            clash = sa.common(sb).Volume
            if clash > 0.01:
                raise RuntimeError(f"{a} and {b} overlap by {clash:.2f} mm³")
    bolt_parts = [x for p in (shell, diffuser, frame, back_diffuser) for x in p.Solids]
    check_assembly(Part.makeCompound(bolt_parts), dict(parts)["Shoe"])

    doc = FreeCAD.newDocument("SparkDeskLight")
    for name, shape in parts:
        doc.addObject("Part::Feature", name).Shape = shape
    doc.recompute()
    doc.saveAs(os.path.join(EXPORT_DIR, "spark_desk_light.FCStd"))
    Part.export(doc.Objects, os.path.join(EXPORT_DIR, "spark_desk_light.step"))

    x_axis = V(1, 0, 0)
    poses = {"TubeShell": (x_axis, 90, shell),      # front face on the bed
             "Diffuser": (x_axis, 90, shell),       # ... in the shell's frame
             "BackFrame": (x_axis, -90, frame),     # outside face on the bed
             "BackDiffuser": (x_axis, -90, frame),  # ... in the frame's frame
             "Shoe": (x_axis, 0, None)}             # as it sits: no supports
    turns = {90: bed_turn(90), -90: bed_turn(-90)}   # the tube pieces lie across the bed
    for name, shape in parts:
        axis, angle, ref = poses[name]
        out = posed(shape, axis, angle, ref or shape)
        if ref is not None:
            out.rotate(V(0, 0, 0), V(0, 0, 1), turns[angle])
        export_stl(out, os.path.join(EXPORT_DIR, f"spark_desk_light_{name.lower()}.stl"))

    sb = shell.BoundBox
    print(f"tube {sb.XLength:.0f} wide x {sb.ZMax:.0f} tall above the base, {WIDTH:.0f} across, "
          f"{SHELL + BACK:.0f} deep; {sb.ZMax + PLINTH_H:.0f} tall overall; turned {turns[90]} and "
          f"{turns[-90]} degrees on the bed")
    for name, shape in parts:
        bb = shape.BoundBox
        print(f"  {name:12s} {bb.XLength:6.1f} x {bb.YLength:5.1f} x {bb.ZLength:6.1f} mm, "
              f"{shape.Volume / 1000:5.1f} cm³")
    # weights from the slicer: the bolt's two plates' yellow and white, less
    # purge, and the shoe at its 10% infill
    print(f"tips at {tip_angle(bolt_parts, dict(parts)['Shoe'], 66.5, SHOE_G):.0f} degrees, the worst way")
    print(f"Wrote {doc.FileName}")


if any(os.path.basename(a) == os.path.basename(__file__) for a in sys.argv[1:]):
    build()   # freecadcmd sets __name__ to the module name, so check argv
