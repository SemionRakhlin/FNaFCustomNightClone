import re
from pathlib import Path

text = Path(__file__).parent.joinpath("t9_extracted", "visio", "pages", "page1.xml").read_text(
    encoding="utf-8"
)

shape_positions = []
for m in re.finditer(r"<Shape ID='(\d+)' NameU='([^']*)'", text):
    shape_positions.append((m.start(), m.group(1), m.group(2)))

def label_for(sid):
    # primary BpmnName on shape block
    idx = text.find(f"<Shape ID='{sid}'")
    if idx < 0:
        return sid
    end = text.find("<Shape ID='", idx + 10)
    if end < 0:
        end = len(text)
    chunk = text[idx:end]
    b = re.search(r"<Row N='BpmnName'><Cell N='Value' V='([^']*)'", chunk)
    if b:
        return b.group(1)
    if "NameU='Start Event'" in chunk[:200]:
        return "Start"
    if "NameU='End Event" in chunk[:200]:
        return "End"
    if "Gateway" in chunk[:200]:
        return "Gateway"
    return shape_positions[[s[1] for s in shape_positions].index(sid)][2] if sid in [s[1] for s in shape_positions] else sid

connects = re.findall(
    r"<Connect FromSheet='(\d+)' FromCell='[^']*' ToSheet='(\d+)' ToCell='[^']*'",
    text,
)
print(f"Connect records: {len(connects)}")
for frm, to in connects:
    print(f"  {frm} ({label_for(frm)}) -> {to} ({label_for(to)})")

print("\nDynamic connector sheet refs:")
for m in re.finditer(
    r"<Shape ID='(\d+)' NameU='Dynamic Connector[^']*'[^>]*>(.*?)(?=<Shape ID='|\Z)",
    text,
    re.DOTALL,
):
    cid = m.group(1)
    refs = re.findall(r"Sheet\.(\d+)!", m.group(0))
    flow_label = re.search(r"<Row N='BpmnName'><Cell N='Value' V='([^']*)'", m.group(0))
    fl = flow_label.group(1) if flow_label else ""
    if len(refs) >= 2:
        print(f"  {refs[0]} -> {refs[1]}  [{fl}]  (connector {cid})")
