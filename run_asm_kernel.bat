nasm -f win64 kernel.asm
gcc -m64 kernel.obj -o kernel.exe
kernel.exe