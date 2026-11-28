import os, subprocess
os.makedirs("build/hc_pipe", exist_ok=True)
open("build/hc_pipe/app.asm", "w").write("""[BITS 16]
[ORG 0x9600]
db 'H', 'X', 'A', 'S', 'M', 0x02
start:
    mov ax, 0xA000
    mov es, ax
    mov byte [es:32160], 0x0E
    ret
""")
subprocess.run(["nasm", "-f", "bin", "build/hc_pipe/app.asm", "-o", "build/hc_pipe/app.bin"], check=True)
