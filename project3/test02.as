.data
value:	.word	7

.text
main:
	lw	$t0, value($gp)		# t0 = 7 (load from memory)
	add	$t1, $t0, $t0		# t1 = 14 (load-use hazard: stall 1)
	li	$v0, 10
	syscall
