"""Extract BPMN elements and flows from Visio page1.xml."""
import re
from pathlib import Path
from collections import defaultdict

PAGE = Path(__file__).parent / "t9_extracted" / "visio" / "pages" / "page1.xml"
raw = PAGE.read_text(encoding="utf-8", errors="replace")

# Top-level shapes only (not nested MasterShape children)
shape_re = re.compile(
    r"<Shape ID='(\d+)' NameU='([^']*)'(?: Name='[^']*')?(?: Type='([^']*)')?",
    re.MULTILINE,
)
bpmn_re = re.compile(r"<Row N='BpmnName'><Cell N='Value' V='([^']*)'")
text_re = re.compile(r"<Text>([^<]*)</Text>")
pinx_re = re.compile(r"<Cell N='PinX' V='([^']*)'")
piny_re = re.compile(r"<Cell N='PinY' V='([^']*)'")
connect_re = re.compile(
    r"<Connect FromSheet='(\d+)' FromCell='[^']*' ToSheet='(\d+)' ToCell='[^']*'"
)
sheet_ref_re = re.compile(r"Sheet\.(\d+)!")

elements = {}
for m in shape_re.finditer(raw):
    sid, nameu, typ = m.group(1), m.group(2), m.group(3) or ""
    if nameu in ("Dynamic Connector",) or typ == "Shape" and "Connector" in nameu:
        continue
    chunk_end = raw.find("<Shape ID='", m.end())
    if chunk_end == -1:
        chunk_end = len(raw)
    chunk = raw[m.start() : chunk_end]
    # only top-level: skip if this shape is inside nested <Shapes> of another
    if chunk.count("<Shape ID='") > 1:
        # take only up to first nested shape block at same level - heuristic
        inner = chunk.find("<Shapes><Shape", len(m.group(0)))
        if inner != -1 and inner < 500:
            chunk = chunk[:inner]

    bpmn = bpmn_re.search(chunk)
    label = bpmn.group(1) if bpmn else ""
    if not label:
        t = text_re.search(chunk)
        if t:
            label = t.group(1).strip()
    pinx = pinx_re.search(chunk)
    piny = piny_re.search(chunk)
    elements[sid] = {
        "id": sid,
        "nameu": nameu,
        "label": label,
        "pinx": float(pinx.group(1)) if pinx else None,
        "piny": float(piny.group(1)) if piny else None,
    }

# Connectors via Dynamic Connector + Connect records
connectors = []
for m in re.finditer(
    r"<Shape ID='(\d+)' NameU='Dynamic Connector'[^>]*>.*?</Shape>",
    raw,
    re.DOTALL,
):
    cid = m.group(1)
    chunk = m.group(0)
    refs = sheet_ref_re.findall(chunk)
    if len(refs) >= 2:
        connectors.append((cid, refs[0], refs[1]))

connects = connect_re.findall(raw)

print("=== BPMN ELEMENTS ===")
for sid in sorted(elements, key=lambda x: int(x)):
    e = elements[sid]
    if e["label"] or any(
        k in e["nameu"]
        for k in (
            "Start",
            "End",
            "Task",
            "Gateway",
            "Event",
            "Intermediate",
            "Pool",
            "Lane",
        )
    ):
        print(
            f"  [{sid}] {e['nameu']}: {e['label']!r} @ ({e['pinx']}, {e['piny']})"
        )

print(f"\n=== SEQUENCE FLOWS (connector sheet refs: {len(connectors)}) ===")
for cid, frm, to in connectors:
    fl = elements.get(frm, {}).get("label") or frm
    tl = elements.get(to, {}).get("label") or to
    print(f"  {frm} ({fl}) -> {to} ({tl})  [connector {cid}]")

print(f"\n=== Connect records ({len(connects)}) ===")
for frm, to in connects[:30]:
    print(f"  {frm} -> {to}")
if len(connects) > 30:
    print(f"  ... +{len(connects)-30} more")
