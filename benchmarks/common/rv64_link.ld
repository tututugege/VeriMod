ENTRY(_start)
SECTIONS {
  . = 0x80000000;
  .text.init : { *(.text.init) }
  . = ALIGN(0x1000);
  .tohost : { *(.tohost) }
  . = ALIGN(0x1000);
  .text : { *(.text*) }
  .rodata : { *(.rodata*) }
  .data : { *(.data*) }
  .sdata : { *(.sdata*) }
  .bss : { __bss_start = .; *(.bss*) *(.sbss*) *(COMMON) __bss_end = .; }
  . = ALIGN(16);
  _stack_top = 0x803ff000;
}
