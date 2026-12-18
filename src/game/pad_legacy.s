# The SDK 4.75 sys_io stub omits cellPadGetInfo. Import its legacy NID using
# the same linker records as the other sys_io imports.
	.section .data.sceFStub.sys_io,"aw"
	.balign 4
legacy_pad_slot:
	.long .cellPadGetInfo

	.section .rodata.sceFNID,"a"
	.balign 4
	.long 0

	.section .psp_libgen_markfunc,""
	.balign 4
	.globl cellPadGetInfo
cellPadGetInfo:
	.long _sys_io_0001_stub_head
	.long legacy_pad_slot
	.long 0x3aaad464
	.long .cellPadGetInfo
	.long cellPadGetInfo
	.size cellPadGetInfo, .-cellPadGetInfo

	.section .sceStub.text,"ax"
	.balign 4
	.globl .cellPadGetInfo
	.type .cellPadGetInfo,@function
.cellPadGetInfo:
	li 12,0
	oris 12,12,legacy_pad_slot@ha
	lwz 12,legacy_pad_slot@l(12)
	std 2,40(1)
	lwz 0,0(12)
	lwz 2,4(12)
	mtctr 0
	bctr
	.size .cellPadGetInfo, .-.cellPadGetInfo
