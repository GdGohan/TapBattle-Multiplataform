@ Embute o shader compilado (vshader.shbin, gerado pelo picasso) e define vshader_shbin / vshader_shbin_size
@ (o bin2s deixava vshader_shbin_size sem definicao no link).
    .section .rodata
    .balign 4
    .global vshader_shbin
vshader_shbin:
    .incbin "vshader.shbin"
vshader_shbin_end:
    .balign 4
    .global vshader_shbin_size
vshader_shbin_size:
    .word vshader_shbin_end - vshader_shbin
