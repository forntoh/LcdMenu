import os
import re
import sys
import shutil


def replace_lines(file_path, replacements):
    with open(file_path, 'r') as file:
        lines = file.readlines()

    with open(file_path, 'w') as file:
        for line in lines:
            for pattern, replacement in replacements.items():
                if re.search(pattern, line):
                    line = replacement + '\n'
            file.write(line)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python prepare_example.py <file_path>")
        sys.exit(1)

    file_path = sys.argv[1]

    # Change the file extension to .cpp
    base = os.path.splitext(file_path)[0]
    new_file_path = base + '.cpp'
    shutil.copyfile(file_path, new_file_path)

    with open(new_file_path, 'r') as f:
        content = f.read()
        if re.search(r'^\s*(?:Button|ButtonAdapter|AnalogButtonAdapter)\s+', content, re.MULTILINE):
            if os.path.basename(file_path) == 'ButtonAdapter.ino':
                # Match the shared Wokwi diagram without changing the example
                # sketch or its hold-to-repeat parameters.
                pins = {'upBtn': 25, 'downBtn': 26, 'enterBtn': 27}
                content = re.sub(
                    r'^(\s*Button\s+(upBtn|downBtn|enterBtn)\s*\(\s*)\d+(?=\s*[,\)])',
                    lambda match: match.group(1) + str(pins[match.group(2)]),
                    content,
                    flags=re.MULTILINE,
                )
                with open(new_file_path, 'w') as output:
                    output.write(content)
            print(new_file_path)
            sys.exit(0)

    replacement1 = """
#include <Button.h>
#include <input/ButtonAdapter.h>"""

    replacement2 = """
Button upBtn(25);
ButtonAdapter upBtnA(&menu, &upBtn, UP);
Button downBtn(26);
ButtonAdapter downBtnA(&menu, &downBtn, DOWN);
Button enterBtn(27);
ButtonAdapter enterBtnA(&menu, &enterBtn, ENTER);
Button backBtn(32);
ButtonAdapter backBtnA(&menu, &backBtn, BACK);
Button leftBtn(33);
ButtonAdapter leftBtnA(&menu, &leftBtn, LEFT);
Button rightBtn(18);
ButtonAdapter rightBtnA(&menu, &rightBtn, RIGHT);
Button backspaceBtn(19);
ButtonAdapter backspaceBtnA(&menu, &backspaceBtn, BACKSPACE);"""

    replacement3 = """
    upBtnA.observe();
    downBtnA.observe();
    enterBtnA.observe();
    backBtnA.observe();
    leftBtnA.observe();
    rightBtnA.observe();
    backspaceBtnA.observe();"""

    replacement4 = """
    upBtn.begin();
    downBtn.begin();
    enterBtn.begin();
    backBtn.begin();
    leftBtn.begin();
    rightBtn.begin();
    backspaceBtn.begin();
    Serial.begin(9600);"""

    replacement5 = """
#define DISPLAY_TIMEOUT 2000
#include <LcdMenu.h>"""

    replacements = {
        r"#include <input/.*Adapter.h>": replacement1,
        r".*Adapter .*\(&menu, .*\);": replacement2,
        r".*\.observe\(\);": replacement3,
        r".*Serial.begin\(.*\);": replacement4,
        r"#include <LcdMenu.h>": replacement5
    }

    replace_lines(new_file_path, replacements)

    # Print the new path
    print(new_file_path)
