# trunk-ignore-all(flake8/F821)
# trunk-ignore-all(ruff/F821)
"""arduino-pico hard-codes a 4 KB stack for the task running setup()/loop(),
which overflows on this board when the node first saves its state. Make the
size configurable with CORE0_STACK_WORDS (default unchanged).
Note: this edits the installed framework package, outside the firmware tree."""
import os

Import("env")

path = os.path.join(env.PioPlatform().get_package_dir("framework-arduinopico"),
                    "cores", "rp2040", "freertos", "freertos-main.cpp")
with open(path, encoding="utf-8") as f:
    src = f.read()

if "CORE0_STACK_WORDS" not in src:
    old = 'xTaskCreate(__core0, "CORE0", 1024,'
    if old not in src:
        raise SystemExit("core0_stack.py: arduino-pico changed, update this script: " + path)
    src = src.replace(old, 'xTaskCreate(__core0, "CORE0", CORE0_STACK_WORDS,', 1)
    guard = "#ifndef CORE0_STACK_WORDS\n#define CORE0_STACK_WORDS 1024\n#endif\n\n"
    src = src.replace("void startFreeRTOS(void) {", guard + "void startFreeRTOS(void) {", 1)
    with open(path, "w", encoding="utf-8") as f:
        f.write(src)
    print("core0_stack.py: patched " + path)
