.globl _main
.p2align 2

_main:
    // 1. 分配栈空间
  sub sp,sp,#16
    // 2. 声明并初始化 a
  mov w0,#42
  str w0,[sp,#0]
    // 3. 声明并初始化 b
  mov w0,#12 
  str w0,[sp,#4]
    // 4. 读取 a 的值作为返回值
  ldr w0,[sp,#0]
    // 5. 恢复栈指针
  add sp,sp,#16
  ret
