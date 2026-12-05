# -*- coding: utf-8 -*-
"""Patch section 2.5 in ПЗ Рахлин docx with game function descriptions."""
import copy
import zipfile
import shutil
from pathlib import Path
import xml.etree.ElementTree as ET

W = "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}"

FUNCTION_LINES = [
    "Для работы приложения были реализованы следующие функции:",
    "",
    "Модуль главного игрового цикла (файл fnaf.cpp):",
    "main() – функция точки входа; инициализирует окно SFML, звуковые ресурсы, игровые объекты и выполняет главный цикл обработки событий, обновления логики и отрисовки;",
    "resetGame() – функция сброса игровой сессии; возвращает игру в меню, обнуляет состояние аниматроников, дверей, энергии, времени и скримеров.",
    "",
    "Модуль меню (класс Menu, файл Menu.h):",
    "Menu() – функция-конструктор; загружает фон меню, шрифт и настраивает надписи кнопок;",
    "draw() – функция отрисовки элементов главного меню;",
    "update() – функция подсветки кнопок при наведении курсора;",
    "isStartPressed() – функция проверки нажатия на кнопку начала игры;",
    "isExitPressed() – функция проверки нажатия на кнопку выхода;",
    "isRegPressed() – функция проверки нажатия на кнопку регистрации;",
    "isChooseLangPressed() – функция проверки нажатия на кнопку смены языка;",
    "swapLang() – функция переключения языка интерфейса меню (русский/английский);",
    "getLang() – функция получения текущего языка интерфейса.",
    "",
    "Модуль пользовательской ночи (класс CustomNight, файл custom_night.h):",
    "CustomNight() – функция-конструктор; настраивает иконку персонажа и элементы выбора уровня IQ;",
    "increasePressed() – функция проверки нажатия на кнопку увеличения IQ;",
    "decreasePressed() – функция проверки нажатия на кнопку уменьшения IQ;",
    "increase() – функция увеличения уровня IQ аниматроника (циклически 0–5);",
    "decrease() – функция уменьшения уровня IQ аниматроника (циклически 0–5);",
    "getIQ() – функция получения текущего значения IQ;",
    "draw() – функция отрисовки блока настройки сложности.",
    "",
    "Модуль базы данных (класс Database, файл Database.h):",
    "Database() – функция-конструктор; открывает файл game.db и создаёт таблицу Players;",
    "~Database() – функция-деструктор; закрывает соединение с базой данных;",
    "execSql() – служебная функция выполнения SQL-запроса;",
    "isOpen() – функция проверки успешного открытия базы данных;",
    "registerPlayer() – функция регистрации нового игрока по имени;",
    "saveScore() – функция сохранения счёта игрока (сумма IQ пройденной ночи).",
    "",
    "Модуль искусственного интеллекта (класс Brain, файл brain.h):",
    "Brain() – функция-конструктор; инициализирует маршруты Бонни, Чики и Фредди;",
    "update() – функция обновления ИИ; по таймеру и уровню IQ инициирует перемещения;",
    "handleSpecificMove() – функция обработки особой логики перемещения каждого аниматроника;",
    "getRoom() – функция получения номера текущей комнаты аниматроника;",
    "getRoomState() – функция определения, какие аниматроники находятся в указанной комнате;",
    "repel() – функция отбрасывания аниматроника от двери при её закрытии;",
    "incrementDoorTimer() – функция накопления времени у двери; при превышении порога возвращает признак атаки;",
    "resetDoorTimer() – функция сброса таймера у двери;",
    "setAILevels() – функция установки уровней IQ для всех противников в начале ночи.",
    "",
    "Модуль аниматроника (структура Animatronic, файл Animatronic.h):",
    "move() – функция перехода аниматроника на следующую позицию по маршруту;",
    "setIQ() – функция установки уровня интеллекта аниматроника.",
    "",
    "Модуль офиса (класс Office, файл office.h):",
    "Office() – функция-конструктор; привязывает текстуру офиса к спрайту;",
    "draw() – функция отрисовки фонового изображения офиса.",
    "",
    "Модуль дверей (класс Door, файлы Door.h, Door.cpp):",
    "Door() – функция-конструктор; настраивает спрайт двери и кадры анимации;",
    "playCloseAnimation() – функция запуска анимации закрытия двери;",
    "playOpenAnimation() – функция запуска анимации открытия двери;",
    "update() – функция пошагового обновления кадра анимации двери;",
    "draw() – функция отрисовки двери;",
    "resetToOpen() – функция сброса двери в открытое состояние;",
    "resetToClosed() – функция сброса двери в закрытое состояние;",
    "getDoorState() – функция получения состояния двери (открыта/закрыта).",
    "",
    "Модуль кнопок дверей (класс Button, файлы Button.h, Button.cpp):",
    "Button() – функция-конструктор; настраивает спрайт кнопки и кадры анимации;",
    "handleClick() – функция обработки клика по кнопке (переключение нажата/отжата);",
    "playPressAnimation() – функция анимации нажатия кнопки;",
    "playReleaseAnimation() – функция анимации отпускания кнопки;",
    "update() – функция обновления кадра анимации кнопки;",
    "draw() – функция отрисовки кнопки;",
    "isHovered() – функция проверки наведения курсора на кнопку;",
    "getButtonState() – функция получения состояния кнопки;",
    "resetToOpen() – функция сброса кнопки в отжатое состояние;",
    "resetToClosed() – функция сброса кнопки в нажатое состояние;",
    "getGlobalBounds() – функция получения границ кнопки для проверки попадания.",
    "",
    "Модуль планшета (класс TabletAnim, файл Tablet.h):",
    "TabletAnim() – функция-конструктор; загружает спрайт-лист планшета;",
    "playOpenAnim() – функция запуска анимации открытия планшета;",
    "playCloseAnim() – функция запуска анимации закрытия планшета;",
    "update() – функция обновления кадров анимации планшета;",
    "draw() – функция отрисовки планшета;",
    "isDone() – функция проверки завершения анимации;",
    "reset() – функция сброса планшета в начальное состояние.",
    "",
    "Модуль переключателя камер (класс Toggle, файл toggle.h):",
    "Toggle() – функция-конструктор; загружает текстуру кнопки планшета;",
    "isHovered() – функция проверки наведения на кнопку открытия/закрытия планшета;",
    "draw() – функция отрисовки кнопки планшета.",
    "",
    "Модуль камер (класс Cameras, файл Cameras.h):",
    "Cameras() – функция-конструктор;",
    "switchCamera() – функция переключения активной камеры по номеру;",
    "refreshView() – функция загрузки изображения камеры с учётом расположения аниматроников;",
    "draw() – функция отрисовки изображения с камеры.",
    "",
    "Модуль кнопок камер (класс CameraButton, файл CameraButton.h):",
    "CameraButton() – функция-конструктор; размещает кнопку выбора камеры;",
    "isPressed() – функция проверки нажатия на кнопку камеры;",
    "update() – функция смены внешнего вида кнопки при наведении;",
    "draw() – функция отрисовки кнопки камеры.",
    "",
    "Модуль энергии (класс Power, файл Power.h):",
    "Power() – функция-конструктор; устанавливает начальный заряд 100 %;",
    "update() – функция расчёта расхода энергии в зависимости от нагрузки;",
    "getAmount() – функция получения текущего уровня энергии.",
    "",
    "Модуль игрового времени (класс Countdown, файл Clock.h):",
    "Countdown() – функция-конструктор;",
    "update() – функция увеличения игрового времени (до 6:00);",
    "getTime() – функция получения текущего часа.",
    "",
    "Модуль скримеров (класс Jumpscare, файл Jumpscare.h):",
    "Jumpscare() – функция-конструктор;",
    "loadAssets() – функция загрузки спрайт-листа скримера;",
    "trigger() – функция запуска воспроизведения скримера;",
    "update() – функция смены кадров анимации скримера;",
    "draw() – функция отрисовки текущего кадра скримера;",
    "isActive() – функция проверки активности скримера;",
    "isFinished() – функция проверки окончания скримера;",
    "reset() – функция сброса скримера;",
    "setFrame() – служебная функция установки текущего кадра из спрайт-листа;",
    "isLoaded() – функция проверки успешной загрузки ресурсов скримера.",
]

START_MARKERS = (
    "Для работы приложения были реализованы следующие функции:",
    "FormCreate()",
)
END_MARKER = "ТЕСТИРОВАНИЕ И АНАЛИЗ ПОЛУЧЕННЫХ РЕЗУЛЬТАТОВ"


def paragraph_text(p):
    parts = []
    for t in p.iter(W + "t"):
        if t.text:
            parts.append(t.text)
        if t.tail:
            parts.append(t.tail)
    return "".join(parts).strip()


def set_paragraph_text(p, text):
    runs = list(p.iter(W + "r"))
    if not runs:
        r = ET.SubElement(p, W + "r")
        t = ET.SubElement(r, W + "t")
        t.text = text
        return
    first_r = runs[0]
    for r in runs[1:]:
        p.remove(r)
    for t in list(first_r.iter(W + "t")):
        first_r.remove(t)
    t = ET.SubElement(first_r, W + "t")
    if text and (text[0] == " " or text[-1] == " "):
        t.set("{http://www.w3.org/XML/1998/namespace}space", "preserve")
    t.text = text


def clone_paragraph(proto):
    return copy.deepcopy(proto)


def main():
    desktop = Path(r"C:\Users\SRakh\Desktop")
    docx_files = list(desktop.glob("*.docx"))
    # ПЗ Рахлин — меньший из двух docx на рабочем столе (шаблон Шкель обычно больше)
    if not docx_files:
        raise SystemExit("На рабочем столе не найдено файлов .docx")
    target = min(docx_files, key=lambda f: f.stat().st_size)

    work = Path(r"C:\coursework\fnaf\fnaf\_pz_patch")
    if work.exists():
        shutil.rmtree(work)
    work.mkdir()
    zip_path = work / "doc.zip"
    shutil.copy2(target, zip_path)

    with zipfile.ZipFile(zip_path, "r") as zin:
        zin.extractall(work / "extracted")

    doc_xml = work / "extracted" / "word" / "document.xml"
    tree = ET.parse(doc_xml)
    root = tree.getroot()
    body = root.find(W + "body")
    children = list(body)

    proto = None
    for ch in children:
        if ch.tag == W + "p" and paragraph_text(ch):
            proto = ch
            break
    if proto is None:
        raise SystemExit("No paragraph prototype found")

    new_children = []
    replacing = False
    for ch in children:
        if ch.tag != W + "p":
            new_children.append(ch)
            continue
        text = paragraph_text(ch)
        if text == END_MARKER:
            replacing = False
            new_children.append(ch)
            continue
        if not replacing and text in START_MARKERS:
            replacing = True
            for line in FUNCTION_LINES:
                np = clone_paragraph(proto)
                set_paragraph_text(np, line)
                new_children.append(np)
            continue
        if replacing:
            continue
        new_children.append(ch)

    for ch in list(body):
        body.remove(ch)
    for ch in new_children:
        body.append(ch)

    tree.write(doc_xml, encoding="UTF-8", xml_declaration=True)

    backup = target.with_name(target.stem + " (резерв)" + target.suffix)
    if not backup.exists():
        shutil.copy2(target, backup)
    out_docx = target

    with zipfile.ZipFile(out_docx, "w", zipfile.ZIP_DEFLATED) as zout:
        for file in (work / "extracted").rglob("*"):
            if file.is_file():
                zout.write(file, file.relative_to(work / "extracted").as_posix())

    txt_path = desktop / "ПЗ_Рахлин_описание_функций.txt"
    txt_path.write_text(
        "2.5. Описание логической структуры программы\n\n" + "\n".join(FUNCTION_LINES),
        encoding="utf-8",
    )
    print(f"Updated: {out_docx}")
    print(f"Text copy: {txt_path}")


if __name__ == "__main__":
    main()
