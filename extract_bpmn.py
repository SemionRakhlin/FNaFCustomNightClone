import re
from pathlib import Path

raw = Path(__file__).parent / "t9_extracted" / "visio" / "pages" / "page1.xml"
text = raw.read_text(encoding="utf-8")

parts = re.split(r"(?=<Shape ID=')", text)
items = []
connectors = []

for p in parts:
    m = re.match(r"<Shape ID='(\d+)' NameU='([^']*)'", p)
    if not m:
        continue
    sid, nameu = m.group(1), m.group(2)

    if nameu == "Dynamic Connector":
        refs = re.findall(r"Sheet\.(\d+)!", p)
        if len(refs) >= 2:
            connectors.append((sid, refs[0], refs[1]))
        continue

    b = re.search(r"<Row N='BpmnName'><Cell N='Value' V='([^']*)'", p)
    label = b.group(1) if b else ""
    if not label and not any(
        x in nameu for x in ("Task", "Event", "Gateway", "Pool", "Lane", "Start", "End")
    ):
        continue
    pinx = re.search(r"<Cell N='PinX' V='([^']*)'", p)
    piny = re.search(r"<Cell N='PinY' V='([^']*)'", p)
    items.append(
        (
            int(sid),
            nameu,
            label,
            float(pinx.group(1)) if pinx else 0,
            float(piny.group(1)) if piny else 0,
        )
    )

items.sort()
labels = {str(i[0]): i[2] or i[1] for i in items}

print("=== ELEMENTS ===")
for sid, nameu, label, x, y in items:
    print(f"{sid:>5} | {nameu:28} | {label} | ({x:.2f},{y:.2f})")

print(f"\n=== FLOWS ({len(connectors)}) ===")
for cid, frm, to in sorted(connectors, key=lambda t: (int(t[1]), int(t[2]))):
    print(f"{frm} ({labels.get(frm, frm)}) -> {to} ({labels.get(to, to)})")
