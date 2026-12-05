# BPMN fix guide — FNAF Custom Night (`t9.vsdx`)

This guide matches your **actual game code** in `fnaf/fnaf.cpp`, `GameState.h`, `brain.h`, and related headers.

A copy of your diagram was analyzed at `c:\coursework\fnaf\t9.vsdx` (from Downloads).

---

## Problems in the current Visio diagram

### 1. Broken connectors (messy arrows)

The file contains **self-loops** and invalid glue, for example:

| Connector ID | From → To | Problem |
|--------------|-----------|---------|
| 421 | 406 → 406 | Start event connects to itself |
| 462 | 422 → 422 | Gateway connects to itself |
| 1310 | 1274 → 1274 | Another self-loop |

**Fix in Visio:** Delete these connectors, then re-draw sequence flows with the **Connector tool** (snap to blue connection points on shape edges). Use **Design → Re-layout** or align shapes on a grid so lines do not cross.

### 2. Wrong “triggers” (BPMN event types)

Common mistakes in your shapes:

| What you have | What BPMN expects | Matching code |
|---------------|-------------------|---------------|
| Many **intermediate events** for clicks (“Закрыть левую дверь”, “Выбрать камеру”) | **User tasks** (rounded rectangles) | Mouse clicks in `fnaf.cpp` |
| **Intermediate events** for conditions (“Дверь закрыта”, “Офис отображен”) | **Exclusive gateway (XOR)** + labels on outgoing arrows | `if (leftDoorClosed)`, `currentState == Playing` |
| “Запустить отсчет 8 минут” as event | **Timer intermediate event** (clock icon) or subprocess with timer | `Countdown` — 1 game hour ≈ 60 s real time, 6 hours total |
| “Пользователь с таким именем уже найден” | **Not implemented** in code (`INSERT OR IGNORE` — silent) | `Database.h` — optional for diagram only |

**Rule:** In BPMN, only use **events** for things that *happen to* the process (time, message, error). **Player actions** are **tasks**. **Decisions** are **gateways**.

### 3. Labels on wrong elements

Several flow labels are stored on connector shapes or duplicated on one shape ID (e.g. shape 727 has four different texts). Each **sequence flow** should have **one** label, leaving an **exclusive gateway**.

### 4. Missing or merged paths

From code, these outcomes must exist:

- **Win:** clock reaches 6 (`Time.getTime() == 6`)
- **Game over:** jumpscare finishes → Enter → menu
- **Exit:** menu Exit closes window (end event)
- **No power game-over** — power is displayed only; do not draw “power = 0 → game over” unless you add it in code

---

## Correct process structure (from your codebase)

### Pool: FNAF Custom Night

Suggested **lanes** (optional but tidy):

1. **Игрок** — clicks, keyboard  
2. **Система** — AI, timers, rendering  

---

### A. Menu subprocess

```
[Start: Запуск приложения]
    → [Task: Отобразить меню]
    → (XOR) Выбор в меню
         ├─ "Старт" / START
         │     → [Task: Настроить уровни AI (Freddy/Bonnie/Chica)]
         │     → [Task: Начать ночь]  →  goes to Playing
         ├─ "Аккаунт" / ACCOUNT
         │     → [Subprocess: Регистрация]  →  back to menu
         ├─ "Язык"  → [Task: Сменить язык]  →  back to same gateway
         └─ "Выход" / EXIT
               → [End: Игра закрыта]
```

**Registration subprocess:**

```
[Task: Ввести имя]
    → [Task: Подтвердить Enter]
    → [Task: Сохранить в БД]
    → [End/merge back to menu]
```

(Code does **not** show “user already exists” — remove that branch or mark as “planned”.)

---

### B. Playing (main night) — loop until Win / Jumpscare

```
[Intermediate: Ночь началась]  (or task "Показать офис")
    → [Task: Запустить логику аниматроников]  (Brain + timers)

Parallel behaviors (use **parallel gateway** OR separate diagram page):

1) Timer branch (system):
   [Timer: каждые ~60 с] → [Task: Увеличить час] → (XOR) час = 6?
        ├─ Да → [End: Победа 6 AM]
        └─ Нет → merge back

2) AI branch (system):
   [Timer: каждые 5 с] → [Task: Попытка хода аниматроника]
        → (XOR по правилам brain.h)
        → merge back

3) Player branch (loop):
   [Task: Выбрать действие]  (office loop)
        ├─ Двери: [Task: Открыть/закрыть левую/правую дверь]
        │           → [Task: Обновить расход энергии]
        ├─ Планшет: hover toggle
        │     → [Task: Анимация открытия планшета]
        │     → [Task: Показать камеры]
        │     → [Task: Выбрать камеру 1–4]
        │     → [Task: Закрыть планшет] (optional)
        └─ merge to office
```

---

### C. Attack at door (per animatronic — use 3 similar fragments or one with “тип”)

**Bonnie** (left, room code 99):

```
[XOR: Bonnie у левой двери?]
  ├─ Нет → continue
  └─ Да → [XOR: Левая дверь закрыта?]
            ├─ Да → [Task: Отогнать Bonnie]  (repel)
            └─ Нет → [Timer: удержание у двери 6 с]
                      → [Task: Скример Bonnie]
                      → [End: Game Over]
```

**Chica** (right, room 88) — same with right door.

**Freddy** (right 88 OR left 99) — two XOR checks in code (`fnaf.cpp` lines 415–431).

---

### D. After Game Over / Win

```
[Task: Показать Game Over / 6 AM]
    → [Intermediate: Нажата Enter]
    → [Task: Сброс состояния (resetGame)]
    → back to [Отобразить меню]
```

---

## Reference diagram (Mermaid)

Paste into [mermaid.live](https://mermaid.live) to preview layout, then mirror in Visio.

```mermaid
flowchart LR
    subgraph Menu
        S([Start]) --> M[Отобразить меню]
        M --> G1{Меню}
        G1 -->|Старт| AI[Настроить AI]
        AI --> P[Начать ночь]
        G1 -->|Аккаунт| R[Регистрация]
        R --> M
        G1 -->|Выход| E1([Игра закрыта])
    end

    P --> O[Офис / ночь]
    O --> G2{Действие игрока}
    G2 -->|Двери| D[Двери + энергия]
    G2 -->|Планшет| C[Камеры]
    D --> O
    C --> O

    O --> T{6 AM?}
    T -->|Да| W([Победа])
    O --> A{Аниматроник у двери?}
    A -->|Да| G3{Дверь закрыта?}
    G3 -->|Да| REP[Отогнать]
    G3 -->|Нет| J[Скример]
    REP --> O
    J --> GO([Game Over])
    W --> M
    GO --> M
```

---

## Step-by-step Visio cleanup

1. **Backup:** `t9_backup.vsdx`
2. **Delete** all connectors that loop to the same shape (406, 422, 1274, …).
3. **One Start event** (thin circle) — “Запуск приложения”.
4. Replace click-label **events** with **tasks**; keep **timer** icons only for:
   - game clock (6 hours),
   - AI tick (~5 s),
   - door wait (6 s before jumpscare).
5. Every **decision** gets an **exclusive gateway (◇)** with **Yes/No** (or Russian) on **outgoing** arrows only.
6. Layout **left → right**: Menu | Playing | End states; put animatronic door logic in a **collapsed subprocess** below Playing to reduce crossing lines.
7. **Route connectors:** right-click line → **Straight connector** or **Right angle**; avoid diagonal spaghetti.
8. Validate: **Process tab → Check diagram** (if available in your Visio version).

---

## Files in this folder

| File | Purpose |
|------|---------|
| `t9.vsdx` | Copy of your diagram for editing |
| `BPMN_FIX_GUIDE.md` | This guide |
| `extract_bpmn.py` / `all_bpmn.txt` | Extracted shape labels (analysis) |

Open `c:\coursework\fnaf\t9.vsdx` in Visio and apply the steps above. If you want, share a screenshot after cleanup and we can verify gateways and triggers against the code again.
