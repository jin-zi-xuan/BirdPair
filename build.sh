#!/bin/bash
set -eu
# Debian x86-64, GCC, GNU binutils, ImageMagick
for img in pair back side hug;do
 convert "$img.png" -alpha associate -depth 8 BGRA:-
done > frames.bin
test "$(stat -c%s frames.bin)" = 1085440
echo '.section .rodata; .balign 4; .global sprites; sprites: .incbin "frames.bin"; .global cuddle; cuddle: .incbin "cuddle.bin"' | as -o sprites.o
imports(){
 name=$1;shift
 { echo "LIBRARY $name.dll";echo EXPORTS; printf '%s\n' "$@"; } > "$name.def"
 # Only the import archive is used. No DLL is shipped.
 for f in "$@"; do echo ".globl $f; $f: ret";done | as -o names.o
 objcopy -O pe-x86-64 names.o names.obj
 ld -mi386pep -shared -e 0 --out-implib "$name.a" names.obj "$name.def" -o "$name.dll"
 rm "$name.dll"
}
imports kernel32 GetModuleHandleA ExitProcess
imports gdi32 GetDeviceCaps CreateSolidBrush DeleteObject SetTextColor SetBkMode RoundRect GetStockObject CreateFontW CreateCompatibleDC CreateDIBSection SelectObject
imports user32 FillRect DrawTextW LoadCursorA RegisterClassA CreateWindowExA SetTimer DefWindowProcA GetMessageA DispatchMessageA ShowWindow SetCapture ReleaseCapture GetCursorPos CreatePopupMenu TrackPopupMenu AppendMenuW DestroyMenu SetForegroundWindow SystemParametersInfoA SetProcessDPIAware UpdateLayeredWindow
gcc -Os -fno-jump-tables -fpie -mabi=ms -mno-red-zone -fshort-wchar -fno-ident -fno-asynchronous-unwind-tables -ffreestanding -fno-stack-protector -c bird.c
ld -mi386pep --subsystem windows --no-insert-timestamp -s -e entry -o BirdPair.exe bird.o sprites.o user32.a gdi32.a kernel32.a
