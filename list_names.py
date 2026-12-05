import re
from pathlib import Path

text = Path(__file__).parent.joinpath("t9_extracted", "visio", "pages", "page1.xml").read_text(
    encoding="utf-8"
)

# Map shape id -> last seen before bpmn name
ids = re.findall(r"<Shape ID='(\d+)' NameU='([^']*)'", text)
bpmn_positions = [(m.start(), m.group(1)) for m in re.finditer(
    r"<Row N='BpmnName'><Cell N='Value' V='([^']*)'", text
)]

# For each bpmn name, find nearest preceding shape id at same nesting
shape_positions = [(m.start(), m.group(1), m.group(2)) for m in re.finditer(
    r"<Shape ID='(\d+)' NameU='([^']*)'", text
)]

results = []
for pos, label in bpmn_positions:
    sid = nameu = None
    for sp, s_id, s_nameu in reversed(shape_positions):
        if sp < pos:
            sid, nameu = s_id, s_nameu
            break
    results.append((int(sid) if sid else -1, nameu or "", label))

results.sort()
for sid, nameu, label in results:
    print(f"{sid:>5} | {nameu:30} | {label}")

# All connector sheet refs from dynamic connectors
print("\n=== CONNECTORS (Sheet refs) ===")
for m in re.finditer(
    r"<Shape ID='(\d+)' NameU='Dynamic Connector'.*?(?=<Shape ID='|\Z)",
    text,
    re.DOTALL,
):
    cid = m.group(1)
    refs = re.findall(r"Sheet\.(\d+)!", m.group(0))
    if len(refs) >= 2:
        print(f"connector {cid}: {refs[0]} -> {refs[1]}")

labels = {str(s): l for s, _, l in results}
# also add empty-label events from ids list
for sid, nameu in ids:
    if sid not in labels and any(k in nameu for k in ("Event", "Gateway", "Task", "Start", "End")):
        labels[sid] = nameu
